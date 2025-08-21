//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SERVICES 10
#define SERVICE_NAME_LENGTH 20

typedef struct {
    char name[SERVICE_NAME_LENGTH];
    int startupTime; // Time in seconds required for the service to start
    int enabled; // Service status (enabled/disabled)
} Service;

Service services[MAX_SERVICES];
int serviceCount = 0;

void addService(const char *name, int startupTime) {
    if (serviceCount < MAX_SERVICES) {
        snprintf(services[serviceCount].name, SERVICE_NAME_LENGTH, "%s", name);
        services[serviceCount].startupTime = startupTime;
        services[serviceCount].enabled = 1; // Enabled by default
        serviceCount++;
    } else {
        printf("Maximum number of services reached. Cannot add more.\n");
    }
}

void disableService(const char *name) {
    for (int i = 0; i < serviceCount; i++) {
        if (strncmp(services[i].name, name, SERVICE_NAME_LENGTH) == 0) {
            services[i].enabled = 0;
            printf("Service %s has been disabled.\n", services[i].name);
            return;
        }
    }
    printf("Service %s not found.\n", name);
}

void optimizeStartup() {
    int totalStartupTime = 0;
    printf("Optimizing startup...\n");
    for (int i = 0; i < serviceCount; i++) {
        if (services[i].enabled) {
            totalStartupTime += services[i].startupTime;
        }
    }
    
    printf("Total startup time for enabled services: %d seconds\n", totalStartupTime);
}

void simulateBoot() {
    int totalTime = 0;
    printf("Booting up...\n");
    for (int i = 0; i < serviceCount; i++) {
        if (services[i].enabled) {
            printf("Starting service: %s... ", services[i].name);
            sleep(services[i].startupTime);
            printf("Completed (took %d seconds)\n", services[i].startupTime);
            totalTime += services[i].startupTime;
        }
    }
    printf("All services started. Total boot time: %d seconds\n", totalTime);
}

void displayServices() {
    printf("Current Services:\n");
    for (int i = 0; i < serviceCount; i++) {
        printf(" - %s (startup time: %d seconds, %s)\n", 
                services[i].name, 
                services[i].startupTime, 
                services[i].enabled ? "enabled" : "disabled");
    }
}

int main() {
    // Initialize services
    addService("Network Service", 2);
    addService("File Service", 3);
    addService("Database Service", 5);
    addService("Logging Service", 1);
    addService("UI Service", 4);

    // Display services before optimization
    displayServices();
    
    // Optimize startup by simulating disabling some services
    disableService("Logging Service");
    disableService("File Service");
    
    // Perform optimization
    optimizeStartup();

    // Simulate the boot process
    simulateBoot();

    return 0;
}