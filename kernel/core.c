// core.c — WSPOS Kernel 0.5 (user-space simulation)
// - Staged init (core -> present desktop -> background modules)
// - Module loader with runtime signature verification (prototype)
// - Simple cooperative "scheduler" loop and IPC stub
//
// Build with: make -C kernel
// Run: ./kernel_sim [--snapshot snapshot-file]
//
// This is a simulation for prototyping. Do NOT run this as privileged kernel code.

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <pthread.h>
#include <unistd.h>
#include <stdint.h>
#include <stdatomic.h>
#include <time.h>
#include <errno.h>
#include <sys/stat.h>

#include "module_api.h"

#define MODULE_DIR "./kernel/modules"
#define SIG_EXT ".sig"
#define SNAPSHOT_FLAG_FILE "./kernel/resume.snapshot"

typedef enum { MOD_OK = 0, MOD_ERR_SIG = 1, MOD_ERR_LOAD = 2 } mod_result_t;

typedef struct {
    char path[512];
    void *handle;
    wsp_module_info_t *info;
    int (*init)(void);
    void (*shutdown)(void);
    char sig_path[512];
} loaded_module_t;

static atomic_int keep_running = 1;

/* --- Prototype signature verification --- */
/* For the beta prototype we expect a .sig file next to the module file containing
   the ASCII string:
     signed-by:dev-proto-hmac-<hex>
   The verify_module_signature() function reads the .sig file and accepts modules
   whose signature string starts with "signed-by:dev-proto-hmac". Replace this
   with TPM/PQ verification in production. */
static int verify_module_signature(const char *module_path, const char *sig_path) {
    FILE *f = fopen(sig_path, "r");
    if (!f) return 0;
    char buf[512];
    if (!fgets(buf, sizeof(buf), f)) { fclose(f); return 0; }
    fclose(f);
    if (strncmp(buf, "signed-by:dev-proto-hmac", 24) == 0) {
        return 1;
    }
    return 0;
}

/* Load a single module with runtime verification */
static mod_result_t load_module(const char *path, loaded_module_t *out) {
    struct stat st;
    if (stat(path, &st) != 0) return MOD_ERR_LOAD;

    char sig_path[512];
    snprintf(sig_path, sizeof(sig_path), "%s%s", path, SIG_EXT);

    if (!verify_module_signature(path, sig_path)) {
        fprintf(stderr, "[core] signature verification failed for %s (sig missing or invalid)\n", path);
        return MOD_ERR_SIG;
    }

    void *hdl = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!hdl) {
        fprintf(stderr, "[core] dlopen failed for %s: %s\n", path, dlerror());
        return MOD_ERR_LOAD;
    }

    wsp_module_info_t *info = (wsp_module_info_t *)dlsym(hdl, "wsp_module_info");
    if (!info) {
        fprintf(stderr, "[core] module %s missing wsp_module_info symbol\n", path);
        dlclose(hdl);
        return MOD_ERR_LOAD;
    }

    int (*mod_init)(void) = dlsym(hdl, "module_init");
    void (*mod_shutdown)(void) = dlsym(hdl, "module_shutdown");

    if (!mod_init) {
        fprintf(stderr, "[core] module %s missing module_init\n", path);
        dlclose(hdl);
        return MOD_ERR_LOAD;
    }

    // store into out
    strncpy(out->path, path, sizeof(out->path)-1);
    out->handle = hdl;
    out->info = info;
    out->init = mod_init;
    out->shutdown = mod_shutdown ? mod_shutdown : NULL;
    strncpy(out->sig_path, sig_path, sizeof(out->sig_path)-1);

    // call init
    int r = out->init();
    if (r != 0) {
        fprintf(stderr, "[core] module %s init returned %d\n", path, r);
        dlclose(hdl);
        return MOD_ERR_LOAD;
    }

    printf("[core] module %s (v%s) loaded successfully (author=%s)\n",
            out->info->name, out->info->version, out->info->author ? out->info->author : "unknown");
    return MOD_OK;
}

static void unload_module(loaded_module_t *m) {
    if (!m || !m->handle) return;
    if (m->shutdown) m->shutdown();
    dlclose(m->handle);
    memset(m, 0, sizeof(*m));
}

/* --- Simple cooperative scheduler & IPC stub --- */
typedef struct {
    void (*task_fn)(void*);
    void *arg;
    int period_ms;
    time_t last_run;
} task_t;

#define MAX_TASKS 16
static task_t tasks[MAX_TASKS];
static int task_count = 0;

int schedule_task(void (*fn)(void*), void *arg, int period_ms) {
    if (task_count >= MAX_TASKS) return -1;
    tasks[task_count].task_fn = fn;
    tasks[task_count].arg = arg;
    tasks[task_count].period_ms = period_ms;
    tasks[task_count].last_run = 0;
    task_count++;
    return 0;
}

void run_scheduler_iteration(void) {
    time_t now = time(NULL);
    for (int i=0;i<task_count;i++) {
        if (tasks[i].last_run == 0 || difftime(now, tasks[i].last_run) * 1000.0 >= tasks[i].period_ms) {
            tasks[i].task_fn(tasks[i].arg);
            tasks[i].last_run = now;
        }
    }
}

/* Example heartbeat task */
void heartbeat_task(void *arg) {
    (void)arg;
    static int tick = 0;
    printf("[sched] heartbeat %d\n", ++tick);
}

/* Background module loader thread */
void *bg_module_loader(void *arg) {
    (void)arg;
    printf("[bg] background module loader started\n");

    // scan module dir
    DIR *d = opendir(MODULE_DIR);
    if (!d) {
        perror("[bg] opendir modules");
        return NULL;
    }
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        if (ent->d_type != DT_REG && ent->d_type != DT_LNK && ent->d_type != DT_UNKNOWN) continue;
        const char *name = ent->d_name;
        // skip hidden
        if (name[0] == '.') continue;
        // only attempt .so modules
        size_t ln = strlen(name);
        if (ln < 4) continue;
        if (strcmp(name + ln - 3, ".so") != 0) continue;
        char path[512];
        snprintf(path, sizeof(path), "%s/%s", MODULE_DIR, name);
        loaded_module_t m;
        int r = load_module(path, &m);
        if (r != MOD_OK) {
            fprintf(stderr, "[bg] failed to load module %s (err=%d)\n", path, r);
            continue;
        }
        // store into a live list? For prototype we load and keep handle alive (m stays in local scope).
        // Prevent dlclose by leaking (prototype only).
        loaded_module_t *saved = malloc(sizeof(loaded_module_t));
        if (saved) *saved = m;
        printf("[bg] module %s loaded and retained in memory (prototype)\n", path);
    }
    closedir(d);
    printf("[bg] background module loader finished\n");
    return NULL;
}

/* Utility: check for snapshot/resume file */
int has_snapshot(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

/* Main */
int main(int argc, char **argv) {
    const char *snapshot_file = SNAPSHOT_FLAG_FILE;
    if (argc >= 2) snapshot_file = argv[1];

    printf("WSPOS Kernel 0.5 (simulation)\n");

    // Stage 0: core init
    printf("[core] initializing trusted microcore...\n");
    sleep(1); // simulate init time

    // If snapshot exists, simulate resume faster
    if (has_snapshot(snapshot_file)) {
        printf("[core] hibernation snapshot found (%s). Performing fast resume sequence...\n", snapshot_file);
        // emulate quick state restore
        sleep(1);
    }

    // Stage 1: present desktop quickly (simulated)
    printf("[boot] staged init: presenting desktop now (simulated <2s)\n");

    // Stage 2: continue staged init in background (load non-critical modules)
    pthread_t bg_thread;
    if (pthread_create(&bg_thread, NULL, bg_module_loader, NULL) != 0) {
        perror("[core] pthread_create");
    }

    // Scheduler: register heartbeat and run loop
    schedule_task(heartbeat_task, NULL, 2); // every 2s

    // Main loop: cooperative scheduler - runs until signal
    while (keep_running) {
        run_scheduler_iteration();
        // sleep short to simulate idle wait
        usleep(250 * 1000);
    }

    // Shutdown sequence (never reached in prototype)
    keep_running = 0;
    pthread_join(bg_thread, NULL);
    printf("[core] shutdown complete\n");
    return 0;
}