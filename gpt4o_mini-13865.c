//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_ITEMS 20

// Buffer to hold produced items
int buffer[BUFFER_SIZE];
int in = 0; // Index for the next item to produce
int out = 0; // Index for the next item to consume

sem_t empty; // Semaphore to count empty slots
sem_t full;  // Semaphore to count full slots
pthread_mutex_t mutex; // Mutex to protect access to the buffer

// Function for the producer thread
void* producer(void* arg) {
    int produced_item;
    for (int i = 0; i < NUM_ITEMS; i++) {
        produced_item = i; // Simple item number being produced
        sem_wait(&empty); // Wait for empty slot
        pthread_mutex_lock(&mutex); // Lock mutex for accessing the buffer

        // Produce item
        buffer[in] = produced_item;
        printf("Produced: %d\n", buffer[in]);
        in = (in + 1) % BUFFER_SIZE; // Advance the index

        pthread_mutex_unlock(&mutex); // Unlock mutex
        sem_post(&full); // Signal that an item is produced

        sleep(rand() % 2); // Random sleep to simulate time taken to produce
    }
    return NULL;
}

// Function for the consumer thread
void* consumer(void* arg) {
    int consumed_item;
    for (int i = 0; i < NUM_ITEMS; i++) {
        sem_wait(&full); // Wait for full slot
        pthread_mutex_lock(&mutex); // Lock mutex for accessing the buffer

        // Consume item
        consumed_item = buffer[out];
        printf("Consumed: %d\n", consumed_item);
        out = (out + 1) % BUFFER_SIZE; // Advance the index

        pthread_mutex_unlock(&mutex); // Unlock mutex
        sem_post(&empty); // Signal that an item has been consumed

        sleep(rand() % 2); // Random sleep to simulate time taken to consume
    }
    return NULL;
}

int main() {
    pthread_t producer_thread, consumer_thread;

    // Initialize semaphores and mutex
    sem_init(&empty, 0, BUFFER_SIZE); // Buffer starts empty
    sem_init(&full, 0, 0); // No items produced initially
    pthread_mutex_init(&mutex, NULL);

    // Create producer and consumer threads
    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    // Wait for both threads to finish
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    // Clean up semaphores and mutex
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("All items produced and consumed! Exiting.\n");
    return 0;
}