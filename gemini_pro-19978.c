//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: retro
// Ancient Boot Optimizer for C Systems

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Constants for boot stages
enum Stages {
    BOOT_INIT,
    LOAD_KERNEL,
    INIT_HARDWARE,
    RUN_KERNEL,
    SHUTDOWN
};

// Boot sequence
const char *boot_sequence[] = {
    "Initialising system...",
    "Loading kernel...",
    "Initialising hardware...",
    "Running kernel...",
    "Shutting down..."
};

// Stage functions
void boot_init();
void load_kernel();
void init_hardware();
void run_kernel();
void shutdown();

// Global variables
bool kernel_loaded = false;
bool hardware_initialised = false;

int main() {
    // Start boot sequence
    boot_init();

    // Load kernel
    if (!kernel_loaded) {
        load_kernel();
    }

    // Initialise hardware
    if (!hardware_initialised) {
        init_hardware();
    }

    // Run kernel
    run_kernel();

    // Shutdown system
    shutdown();

    return 0;
}

void boot_init() {
    // Perform power-on self-test (POST)
    printf("%s\n", boot_sequence[BOOT_INIT]);
}

void load_kernel() {
    // Load kernel from disk
    printf("%s\n", boot_sequence[LOAD_KERNEL]);
    kernel_loaded = true;
}

void init_hardware() {
    // Initialise memory, I/O devices, and interrupts
    printf("%s\n", boot_sequence[INIT_HARDWARE]);
    hardware_initialised = true;
}

void run_kernel() {
    // Start kernel execution
    printf("%s\n", boot_sequence[RUN_KERNEL]);
    // Simulate kernel running
    while (true) {
        // Perform kernel tasks
        printf("Kernel running...\n");
    }
}

void shutdown() {
    // Power down system
    printf("%s\n", boot_sequence[SHUTDOWN]);
}