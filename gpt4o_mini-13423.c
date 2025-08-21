//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SERVICES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int bootOrder;
    int running;
} Service;

Service services[MAX_SERVICES];
int serviceCount = 0;

void addService(const char* name, int bootOrder) {
    if (serviceCount < MAX_SERVICES) {
        strncpy(services[serviceCount].name, name, MAX_NAME_LENGTH);
        services[serviceCount].bootOrder = bootOrder;
        services[serviceCount].running = 0; // Initially not running
        serviceCount++;
    } else {
        printf("Cannot add service: Maximum service limit reached.\n");
    }
}

int compareServices(const void* a, const void* b) {
    Service* serviceA = (Service*)a;
    Service* serviceB = (Service*)b;
    return serviceA->bootOrder - serviceB->bootOrder;
}

void startService(Service* service) {
    printf("Starting service: %s\n", service->name);
    // Simulate starting the service
    service->running = 1;
    sleep(1); // Simulate delay
    printf("Service %s started successfully.\n", service->name);
}

void displayServices() {
    printf("\nServices loaded:\n");
    for (int i = 0; i < serviceCount; i++) {
        printf("Name: %s, Boot Order: %d, Status: %s\n", 
               services[i].name, 
               services[i].bootOrder, 
               services[i].running ? "Running" : "Not Running");
    }
}

void optimizeBootSequence() {
    printf("\nOptimizing boot sequence...\n");
    qsort(services, serviceCount, sizeof(Service), compareServices);
}

void bootSystem() {
    optimizeBootSequence();
    for (int i = 0; i < serviceCount; i++) {
        startService(&services[i]);
    }
}

int main() {
    printf("Welcome to the System Boot Optimizer!\n");

    // Sample services
    addService("Network Service", 2);
    addService("Database Service", 3);
    addService("File System Service", 1);
    addService("Logging Service", 4);
    
    displayServices();
    
    printf("\nBooting the system...\n");
    bootSystem();
    
    printf("\nAll services have been started successfully!\n");

    // Final service states
    displayServices();
    
    return 0;
}