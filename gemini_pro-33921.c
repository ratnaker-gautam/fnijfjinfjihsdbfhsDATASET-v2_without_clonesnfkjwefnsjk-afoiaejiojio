//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Warehouse capacity
#define CAPACITY 100

// Number of producers and consumers
#define NUM_PRODUCERS 5
#define NUM_CONSUMERS 3

// Mutex to protect the warehouse
pthread_mutex_t warehouse_mutex = PTHREAD_MUTEX_INITIALIZER;

// Semaphore to signal when the warehouse is full
sem_t warehouse_full;

// Semaphore to signal when the warehouse is empty
sem_t warehouse_empty;

// Warehouse inventory
int inventory = 0;

// Producer thread function
void *producer(void *arg) {
    while (1) {
        // Wait for the warehouse to have space
        sem_wait(&warehouse_empty);

        // Acquire the warehouse lock
        pthread_mutex_lock(&warehouse_mutex);

        // Increment the inventory
        inventory++;

        // Release the warehouse lock
        pthread_mutex_unlock(&warehouse_mutex);

        // Signal that the warehouse is not empty
        sem_post(&warehouse_full);
    }

    return NULL;
}

// Consumer thread function
void *consumer(void *arg) {
    while (1) {
        // Wait for the warehouse to have items
        sem_wait(&warehouse_full);

        // Acquire the warehouse lock
        pthread_mutex_lock(&warehouse_mutex);

        // Decrement the inventory
        inventory--;

        // Release the warehouse lock
        pthread_mutex_unlock(&warehouse_mutex);

        // Signal that the warehouse is not full
        sem_post(&warehouse_empty);
    }

    return NULL;
}

int main() {
    // Initialize the semaphores
    sem_init(&warehouse_full, 0, 0);
    sem_init(&warehouse_empty, 0, CAPACITY);

    // Create the producer and consumer threads
    pthread_t producer_threads[NUM_PRODUCERS];
    pthread_t consumer_threads[NUM_CONSUMERS];
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_create(&producer_threads[i], NULL, producer, NULL);
    }
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_create(&consumer_threads[i], NULL, consumer, NULL);
    }

    // Join the threads
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producer_threads[i], NULL);
    }
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumer_threads[i], NULL);
    }

    // Destroy the semaphores
    sem_destroy(&warehouse_full);
    sem_destroy(&warehouse_empty);

    return 0;
}