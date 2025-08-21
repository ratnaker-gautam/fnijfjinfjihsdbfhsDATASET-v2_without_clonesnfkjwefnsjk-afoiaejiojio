//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define NUM_WARRIORS 5
#define NUM_RESOURCES 2

sem_t resources; // Semaphore to control the shared resources
pthread_mutex_t lock; // Mutex for critical section control

// Structure to represent a warrior
typedef struct {
    int id;
    int resources_collected;
} Warrior;

// Function that simulates scavenging for resources
void* scavenge(void* arg) {
    Warrior* warrior = (Warrior*) arg;
    while (warrior->resources_collected < NUM_RESOURCES) {
        printf("Warrior %d is searching for resources...\n", warrior->id);
        sleep(rand() % 3); // Simulate searching time

        // Request to use resources
        if (sem_trywait(&resources) == 0) {
            pthread_mutex_lock(&lock); // Enter critical section
            warrior->resources_collected++;
            printf("Warrior %d found a resource! Total: %d\n",
                    warrior->id, warrior->resources_collected);
            pthread_mutex_unlock(&lock); // Exit critical section
            
            // Use resources for a while
            printf("Warrior %d is using the resource...\n", warrior->id);
            sleep(rand() % 3); // Simulate using time
            sem_post(&resources); // Release resources
        } else {
            printf("Warrior %d couldn't find any resources, continuing to search...\n", warrior->id);
        }
    }
    printf("Warrior %d has collected enough resources!\n", warrior->id);
    return NULL;
}

int main() {
    pthread_t warriors[NUM_WARRIORS];
    Warrior warrior_data[NUM_WARRIORS];

    // Initialize semaphore with the number of resources available
    sem_init(&resources, 0, NUM_RESOURCES);
    pthread_mutex_init(&lock, NULL);

    // Create warrior threads
    for (int i = 0; i < NUM_WARRIORS; i++) {
        warrior_data[i].id = i + 1;
        warrior_data[i].resources_collected = 0;
        pthread_create(&warriors[i], NULL, scavenge, (void*)&warrior_data[i]);
    }

    // Wait for all warriors to finish
    for (int i = 0; i < NUM_WARRIORS; i++) {
        pthread_join(warriors[i], NULL);
    }

    // Clean up
    sem_destroy(&resources);
    pthread_mutex_destroy(&lock);

    printf("All warriors have collected enough resources and survived the wasteland!\n");
    return 0;
}