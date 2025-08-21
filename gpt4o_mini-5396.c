//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SERVICES 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int priority;
    int load_time; // in milliseconds
} Service;

typedef struct {
    Service services[MAX_SERVICES];
    int count;
} BootOptimizer;

// Function to initialize the BootOptimizer
void initializeOptimizer(BootOptimizer *optimizer) {
    optimizer->count = 0;
}

// Function to add a service
int addService(BootOptimizer *optimizer, const char *name, int priority, int load_time) {
    if (optimizer->count >= MAX_SERVICES) {
        return -1; // Maximum services reached
    }
    
    strcpy(optimizer->services[optimizer->count].name, name);
    optimizer->services[optimizer->count].priority = priority;
    optimizer->services[optimizer->count].load_time = load_time;
    optimizer->count++;
    return 0;
}

// Function to compare services based on priority and load time
int compareServices(const void *a, const void *b) {
    Service *serviceA = (Service *)a;
    Service *serviceB = (Service *)b;
    
    // Sort primarily by priority, then by load time
    if (serviceA->priority != serviceB->priority) {
        return serviceB->priority - serviceA->priority; // Higher priority first
    }
    return serviceA->load_time - serviceB->load_time; // Lower load time first
}

// Function to optimize boot services based on priority and load time
void optimizeBoot(BootOptimizer *optimizer) {
    qsort(optimizer->services, optimizer->count, sizeof(Service), compareServices);
}

// Function to display the services
void displayServices(BootOptimizer *optimizer) {
    printf("Optimized Boot Services:\n");
    printf("%-30s %-10s %-10s\n", "Service Name", "Priority", "Load Time");
    printf("---------------------------------------------------------\n");
    
    for (int i = 0; i < optimizer->count; i++) {
        printf("%-30s %-10d %-10d\n", optimizer->services[i].name, optimizer->services[i].priority, optimizer->services[i].load_time);
    }
}

// Function to simulate load time and calculate statistics
void simulateLoad(BootOptimizer *optimizer) {
    printf("\nSimulating Boot Load Time...\n");
    
    for (int i = 0; i < optimizer->count; i++) {
        printf("Loading %s...", optimizer->services[i].name);
        clock_t start_time = clock();
        
        // Simulating load time
        usleep(optimizer->services[i].load_time * 1000);
        
        clock_t end_time = clock();
        double elapsed_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
        printf(" Loaded in %.2f seconds\n", elapsed_time);
    }
}

int main() {
    BootOptimizer optimizer;
    initializeOptimizer(&optimizer);

    // Adding services with random priorities and load times
    addService(&optimizer, "Network Service", 3, 150);
    addService(&optimizer, "File System Service", 2, 200);
    addService(&optimizer, "User Interface", 5, 100);
    addService(&optimizer, "Database Service", 4, 250);
    addService(&optimizer, "Security Service", 1, 300);

    // Optimize boot order
    optimizeBoot(&optimizer);
    
    // Display optimized boot services
    displayServices(&optimizer);

    // Simulate load time for services
    simulateLoad(&optimizer);

    return 0;
}