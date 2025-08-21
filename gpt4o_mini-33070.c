//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_SERVICES 5

// Structure to represent a service
typedef struct {
    int id;
    const char *name;
} Service;

// Function to simulate service startup
void *start_service(void *arg) {
    Service *service = (Service *)arg;

    printf("Starting service: %s...\n", service->name);
    // Simulate time taken to start the service
    int startup_time = rand() % 5 + 1; // Random time between 1 and 5 seconds
    sleep(startup_time);
    printf("Service %s started in %d seconds.\n", service->name, startup_time);
    
    return NULL;
}

// Function to perform boot optimization
void optimize_boot(Service *services, int num_services) {
    pthread_t threads[NUM_SERVICES];

    for (int i = 0; i < num_services; i++) {
        printf("Queueing service for startup: %s\n", services[i].name);
        pthread_create(&threads[i], NULL, start_service, (void *)&services[i]);
    }

    // Wait for all services to complete
    for (int i = 0; i < num_services; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All services have been successfully started! Your system is ready!\n");
}

int main() {
    srand(time(0)); // Seed for random number generation
    printf("Welcome to the Brave Boot Optimizer!\n");

    // Define services to be started
    Service services[NUM_SERVICES] = {
        {1, "Network Service"},
        {2, "Database Service"},
        {3, "Logging Service"},
        {4, "Web Server"},
        {5, "Cache Service"}
    };

    // Start optimization
    optimize_boot(services, NUM_SERVICES);

    return 0;
}