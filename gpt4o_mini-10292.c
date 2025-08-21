//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3
#define NUM_LOADER_THREADS 2

sem_t emptyBags; // semaphore to count empty bags
sem_t loadedBags; // semaphore to count loaded bags
pthread_mutex_t mutex; // mutex for critical section
int totalBags = 0; // counter for total bags loaded

void* loader(void* arg) {
    int loaderId = *((int*)arg);
    while(1) {
        // Wait for an empty bag
        sem_wait(&emptyBags);
        
        pthread_mutex_lock(&mutex); // enter critical section

        // Simulate loading a bag
        printf("Loader %d is loading a bag...\n", loaderId);
        sleep(rand() % 3); // simulate loading time
        totalBags++;
        printf("Loader %d loaded a bag. Total bags loaded: %d\n", loaderId, totalBags);

        pthread_mutex_unlock(&mutex); // leave critical section

        // Signal that a bag is now loaded
        sem_post(&loadedBags);
    }
    return NULL;
}

void* conveyor_belt(void* arg) {
    int conveyorId = *((int*)arg);
    while(1) {
        // Wait for a loaded bag
        sem_wait(&loadedBags);
        
        pthread_mutex_lock(&mutex); // enter critical section

        // Simulate moving a bag on the conveyor
        printf("Conveyor %d is moving a bag...\n", conveyorId);
        sleep(rand() % 2); // simulate moving time
        printf("Conveyor %d has moved a bag to the terminal.\n", conveyorId);

        pthread_mutex_unlock(&mutex); // leave critical section

        // Signal that a bag has been moved
        sem_post(&emptyBags);
    }
    return NULL;
}

int main() {
    pthread_t loaders[NUM_LOADER_THREADS];
    pthread_t conveyors[NUM_CONVEYORS];
    int loaderIds[NUM_LOADER_THREADS];
    int conveyorIds[NUM_CONVEYORS];

    // Initialize semaphores and mutex
    sem_init(&emptyBags, 0, MAX_BAGS); // start with MAX_BAGS empty
    sem_init(&loadedBags, 0, 0); // start with 0 loaded
    pthread_mutex_init(&mutex, NULL);

    // Create loaders
    for(int i = 0; i < NUM_LOADER_THREADS; i++) {
        loaderIds[i] = i + 1;
        pthread_create(&loaders[i], NULL, loader, (void*)&loaderIds[i]);
    }

    // Create conveyors
    for(int i = 0; i < NUM_CONVEYORS; i++) {
        conveyorIds[i] = i + 1;
        pthread_create(&conveyors[i], NULL, conveyor_belt, (void*)&conveyorIds[i]);
    }

    // Join threads (this is not strictly needed as the threads run indefinitely)
    for(int i = 0; i < NUM_LOADER_THREADS; i++) {
        pthread_join(loaders[i], NULL);
    }
    for(int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(conveyors[i], NULL);
    }

    // Clean up (not reached in this infinite loop)
    sem_destroy(&emptyBags);
    sem_destroy(&loadedBags);
    pthread_mutex_destroy(&mutex);

    return 0;
}