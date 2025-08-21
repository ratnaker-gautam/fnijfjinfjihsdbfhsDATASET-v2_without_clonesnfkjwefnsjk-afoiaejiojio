//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3

sem_t emptySlots; // Semaphore for empty slots in the baggage claim area
sem_t fullSlots;  // Semaphore for filled slots
pthread_mutex_t mutex; // Mutex for critical section

int baggageClaim[MAX_BAGS]; // Circular buffer for baggage
int in = 0; // Index for adding bags
int out = 0; // Index for removing bags

// Function to simulate the arrival of baggage at the claim area
void *arrival(void *arg) {
    int bagId;
    while (1) {
        bagId = rand() % 1000; // Random bag ID
        printf("New bag arrived: %d\n", bagId);
        
        // Wait for an empty slot
        sem_wait(&emptySlots);
        pthread_mutex_lock(&mutex);

        // Add bag to circular buffer
        baggageClaim[in] = bagId;
        in = (in + 1) % MAX_BAGS;

        pthread_mutex_unlock(&mutex);
        sem_post(&fullSlots); // Signal that there is a filled slot

        sleep(rand() % 3 + 1); // Simulating arrival time
    }
    return NULL;
}

// Function to simulate retrieval of baggage from the claim area
void *retrieval(void *arg) {
    int bagId;
    while (1) {
        // Wait for a filled slot
        sem_wait(&fullSlots);
        pthread_mutex_lock(&mutex);

        // Retrieve bag from circular buffer
        bagId = baggageClaim[out];
        out = (out + 1) % MAX_BAGS;

        printf("Bag retrieved: %d\n", bagId);
        
        pthread_mutex_unlock(&mutex);
        sem_post(&emptySlots); // Signal that there is now an empty slot

        sleep(rand() % 3 + 1); // Simulating retrieval time
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for random function
    pthread_t arrivalThread, retrievalThreads[NUM_CONVEYORS];

    // Initialize semaphores and mutex
    sem_init(&emptySlots, 0, MAX_BAGS);
    sem_init(&fullSlots, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Create the arrival thread
    pthread_create(&arrivalThread, NULL, arrival, NULL);

    // Create retrieval threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&retrievalThreads[i], NULL, retrieval, NULL);
    }

    // Join the threads (not necessary in this infinite loop case)
    pthread_join(arrivalThread, NULL);
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(retrievalThreads[i], NULL);
    }

    // Cleanup (not reachable in current setup)
    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
    pthread_mutex_destroy(&mutex);

    return 0;
}