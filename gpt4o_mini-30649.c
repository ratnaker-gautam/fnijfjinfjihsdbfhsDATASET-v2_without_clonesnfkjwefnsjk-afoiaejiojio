//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3

sem_t empty;
sem_t full;
pthread_mutex_t mutex;

int bags[MAX_BAGS];
int in = 0, out = 0;

void* bagProducer(void* arg) {
    while (1) {
        int bagId = rand() % 1000; // Random bag ID
        sleep(rand() % 3); // Random delay to simulate bag arrival

        sem_wait(&empty); // Wait for an empty slot
        pthread_mutex_lock(&mutex);
        
        bags[in] = bagId; // Produce a bag
        printf("Producer: Bag %d produced and placed on conveyor.\n", bagId);
        in = (in + 1) % MAX_BAGS;

        pthread_mutex_unlock(&mutex);
        sem_post(&full); // Signal that a new bag is available
    }
}

void* bagConsumer(void* arg) {
    while (1) {
        sem_wait(&full); // Wait until there's a bag to process
        pthread_mutex_lock(&mutex);

        int bagId = bags[out]; // Consume a bag
        printf("Consumer: Bag %d picked up from conveyor.\n", bagId);
        out = (out + 1) % MAX_BAGS;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty); // Signal that a slot is now free

        sleep(rand() % 4); // Random processing time for bag
        printf("Consumer: Bag %d processed successfully.\n", bagId);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    sem_init(&empty, 0, MAX_BAGS); // Initialize empty semaphore
    sem_init(&full, 0, 0); // Initialize full semaphore
    pthread_mutex_init(&mutex, NULL);

    pthread_t producers[NUM_CONVEYORS];
    pthread_t consumers[NUM_CONVEYORS];

    // Create producer threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&producers[i], NULL, bagProducer, NULL);
    }

    // Create consumer threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&consumers[i], NULL, bagConsumer, NULL);
    }

    // Join threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }

    // Cleanup not expected to reach here, as the threads run infinitely
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);
    
    return 0; // Return success (will not reach here)
}