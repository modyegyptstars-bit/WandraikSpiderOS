// audio_sdk.h — SpiderSound minimal plugin API.
// Plugins must implement the entry points below to be bridged by the SpiderSound host.

#ifndef AUDIO_SDK_H
#define AUDIO_SDK_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float *input;      // interleaved float32 samples
    float *output;     // output buffer
    uint32_t frames;   // number of frames
    uint32_t channels; // channels per frame
    double sample_rate;
    void *host_context; // host opaque pointer
} audio_process_t;

// Plugin lifecycle
int plugin_initialize(void **plugin_state, double sample_rate, uint32_t channels);
int plugin_process(void *plugin_state, audio_process_t *proc);
int plugin_set_param(void *plugin_state, const char *key, const char *value);
int plugin_shutdown(void *plugin_state);

#ifdef __cplusplus
}
#endif

#endif // AUDIO_SDK_H