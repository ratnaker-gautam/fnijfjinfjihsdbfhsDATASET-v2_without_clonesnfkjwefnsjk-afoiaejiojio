//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: synchronous
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_ATTEMPTS 5
#define SLEEP_INTERVAL 1

void loadBootLoader() {
    printf("Loading Boot Loader...\n");
    sleep(SLEEP_INTERVAL);
    printf("Boot Loader Loaded.\n\n");
}

void initializeKernel() {
    printf("Initializing Kernel...\n");
    sleep(SLEEP_INTERVAL);
    printf("Kernel Initialized.\n\n");
}

void loadDrivers() {
    printf("Loading Drivers...\n");
    for (int i = 1; i <= MAX_ATTEMPTS; i++) {
        sleep(SLEEP_INTERVAL);
        printf("Driver %d of %d loaded.\n", i, MAX_ATTEMPTS);
    }
    printf("All Drivers Loaded.\n\n");
}

void initializeServices() {
    printf("Initializing System Services...\n");
    for (int i = 1; i <= MAX_ATTEMPTS; i++) {
        sleep(SLEEP_INTERVAL);
        printf("Service %d of %d initialized.\n", i, MAX_ATTEMPTS);
    }
    printf("All Services Initialized.\n\n");
}

void finalizeBoot() {
    printf("Finalizing Boot...\n");
    sleep(SLEEP_INTERVAL);
    printf("Boot Process Complete. System Ready to Use!\n");
}

int main() {
    printf("System Boot Optimizer Simulation\n");
    printf("---------------------------------\n");
    
    loadBootLoader();
    initializeKernel();
    loadDrivers();
    initializeServices();
    finalizeBoot();

    return 0;
}