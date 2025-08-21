//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SERVICES 10
#define MAX_ATTEMPTS 5

typedef struct {
    char serviceName[30];
    int startTime; // in seconds
    int status; // 0 for stopped, 1 for running
} Service;

void initializeServices(Service services[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(services[i].serviceName, sizeof(services[i].serviceName), "Service%d", i + 1);
        services[i].startTime = rand() % 10 + 1; // Random start time between 1 to 10 seconds
        services[i].status = 0; // Initially stopped
    }
}

void bootSystem(Service services[], int count) {
    int totalStartTime = 0;

    printf("Booting System...\n");
    for (int i = 0; i < count; i++) {
        printf("Starting %s... ", services[i].serviceName);
        // Simulate service starting
        services[i].status = 1; // Set status to running
        totalStartTime += services[i].startTime;
        sleep(services[i].startTime);
        printf("Started in %d seconds.\n", services[i].startTime);
    }
    printf("All services started. Total boot time: %d seconds.\n", totalStartTime);
}

int optimizeBoot(Service services[], int count) {
    int totalTimeSaved = 0;

    for (int i = 0; i < count; i++) {
        if (services[i].status == 1 && services[i].startTime > 5) {
            printf("Optimizing %s...\n", services[i].serviceName);
            services[i].startTime -= 2; // Try to reduce start time by 2 seconds
            totalTimeSaved += 2;
            printf("Optimized %s to %d seconds.\n", services[i].serviceName, services[i].startTime);
        }
    }
    return totalTimeSaved;
}

int main() {
    srand(time(0));
    Service services[MAX_SERVICES];
    int totalServices = MAX_SERVICES;
    int totalTimeSaved;

    initializeServices(services, totalServices);
    bootSystem(services, totalServices);
    
    printf("\n**** Boot Optimization ****\n");
    totalTimeSaved = optimizeBoot(services, totalServices);

    if (totalTimeSaved > 0) {
        printf("Total time saved during optimization: %d seconds.\n", totalTimeSaved);
    } else {
        printf("No time saved during optimization.\n");
    }

    printf("Rebooting...\n");
    bootSystem(services, totalServices);
    printf("Reboot completed.\n");

    return 0;
}