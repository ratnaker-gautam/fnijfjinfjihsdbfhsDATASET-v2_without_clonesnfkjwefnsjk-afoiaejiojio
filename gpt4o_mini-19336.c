//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_COMPONENTS 5

// Structure to hold component information
typedef struct {
    int id;
    char name[20];
    int boot_time; // Time taken to boot in seconds
} Component;

Component components[NUM_COMPONENTS] = {
    {0, "Kernel", 3},
    {1, "Drivers", 2},
    {2, "Services", 4},
    {3, "User Interface", 5},
    {4, "Network", 3},
};

// Function to simulate the boot process of a component
void* boot_component(void* arg) {
    Component* component = (Component*)arg;
    printf("Starting boot for %s...\n", component->name);
    sleep(component->boot_time);
    printf("%s booted in %d seconds.\n", component->name, component->boot_time);
    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_COMPONENTS];
    int rc;
    srand(time(NULL));
    
    // Create threads for each component
    for (int i = 0; i < NUM_COMPONENTS; i++) {
        rc = pthread_create(&threads[i], NULL, boot_component, (void*)&components[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread for component %s: %d\n", components[i].name, rc);
            exit(1);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_COMPONENTS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All components booted successfully.\n");
    
    // Calculate total boot time for simulation
    int total_boot_time = 0;
    for (int i = 0; i < NUM_COMPONENTS; i++) {
        total_boot_time += components[i].boot_time;
    }

    printf("Total boot time (not optimized): %d seconds\n", total_boot_time);
    printf("Optimized boot time (parallel execution): approximately %d seconds\n", 
           (total_boot_time / 2) + 1); // Simplified optimization

    return 0;
}