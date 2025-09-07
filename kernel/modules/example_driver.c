// example_driver.c - sample module for WSPOS kernel prototype
// Build as shared object and sign (scripts/sign_module.py)
//
// Module demonstrates the required symbol wsp_module_info and module_init/module_shutdown.

#include <stdio.h>
#include "module_api.h"

wsp_module_info_t wsp_module_info = {
    .name = "example_driver",
    .version = "0.1",
    .author = "WSPOS Team",
};

int module_init(void) {
    printf("[example_driver] module_init called\n");
    // simulate driver registration
    return 0;
}

void module_shutdown(void) {
    printf("[example_driver] module_shutdown called\n");
}