//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_SERVICES 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int priority; // Lower number means higher priority
    int isActive; // Status of the service (active or not)
} Service;

Service services[MAX_SERVICES];
int serviceCount = 0;

// Function prototypes
void addService(const char *name, int priority);
void optimizeBoot();
void displayServices();

int main() {
    printf("Welcome to the System Boot Optimizer!\n");

    // Sample services
    addService("Network", 3);
    addService("Database", 1);
    addService("Logging", 4);
    addService("Graphics", 2);
    addService("Security", 1);
    addService("Scheduler", 2);

    displayServices();

    printf("\nStarting boot optimization...\n");
    optimizeBoot();
    
    return 0;
}

void addService(const char *name, int priority) {
    if (serviceCount < MAX_SERVICES) {
        strncpy(services[serviceCount].name, name, NAME_LENGTH);
        services[serviceCount].priority = priority;
        services[serviceCount].isActive = 0; // Initially inactive
        serviceCount++;
    } else {
        printf("Maximum number of services reached!\n");
    }
}

void *startService(void *arg) {
    Service *service = (Service *)arg;
    service->isActive = 1; // Set service as active
    printf("Service %s is starting...\n", service->name);
    sleep(1); // Simulate some work being done
    printf("Service %s has started.\n", service->name);
    return NULL;
}

void optimizeBoot() {
    pthread_t threads[MAX_SERVICES];
    int i, j;

    // Sort services by priority (simple bubble sort for demonstration)
    for (i = 0; i < serviceCount - 1; i++) {
        for (j = 0; j < serviceCount - i - 1; j++) {
            if (services[j].priority > services[j + 1].priority) {
                Service temp = services[j];
                services[j] = services[j + 1];
                services[j + 1] = temp;
            }
        }
    }

    // Start all services in the order of their priority
    for (i = 0; i < serviceCount; i++) {
        pthread_create(&threads[i], NULL, startService, &services[i]);
    }
    
    // Wait for all services to finish
    for (i = 0; i < serviceCount; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All services have been started successfully. Boot optimization complete.\n");
}

void displayServices() {
    printf("\nRegistered Services:\n");
    printf("Name                Priority    Status\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < serviceCount; i++) {
        printf("%-20s %-10d %s\n", services[i].name, 
            services[i].priority, 
            services[i].isActive ? "Active" : "Inactive");
    }
}