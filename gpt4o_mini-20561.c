//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 10
#define NUM_PRODUCERS 3
#define NUM_CONSUMERS 3
#define NUM_ITEMS 20

int buffer[BUFFER_SIZE];
int count = 0;
sem_t empty;
sem_t full;
pthread_mutex_t mutex;

void *producer(void *id) {
    int producer_id = *((int *)id);
    for (int i = 0; i < NUM_ITEMS; ++i) {
        // Produce an item
        int item = rand() % 100;
        sem_wait(&empty); // Decrease the empty semaphore
        pthread_mutex_lock(&mutex); // Lock the buffer

        buffer[count++] = item; // Add the item to the buffer
        printf("Producer %d produced %d (Buffer count: %d)\n", producer_id, item, count);

        pthread_mutex_unlock(&mutex); // Unlock the buffer
        sem_post(&full); // Increase the full semaphore

        sleep(rand() % 2); // Sleep for random time
    }
    return NULL;
}

void *consumer(void *id) {
    int consumer_id = *((int *)id);
    for (int i = 0; i < NUM_ITEMS; ++i) {
        sem_wait(&full); // Decrease the full semaphore
        pthread_mutex_lock(&mutex); // Lock the buffer

        int item = buffer[--count]; // Remove an item from the buffer
        printf("Consumer %d consumed %d (Buffer count: %d)\n", consumer_id, item, count);

        pthread_mutex_unlock(&mutex); // Unlock the buffer
        sem_post(&empty); // Increase the empty semaphore

        sleep(rand() % 2); // Sleep for random time
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_PRODUCERS], consumers[NUM_CONSUMERS];
    int producer_ids[NUM_PRODUCERS], consumer_ids[NUM_CONSUMERS];

    // Initialize semaphores and mutex
    sem_init(&empty, 0, BUFFER_SIZE); // Initialize empty semaphore to buffer size
    sem_init(&full, 0, 0); // Initialize full semaphore to 0
    pthread_mutex_init(&mutex, NULL); // Initialize mutex

    // Create producer threads
    for (int i = 0; i < NUM_PRODUCERS; ++i) {
        producer_ids[i] = i + 1;
        if (pthread_create(&producers[i], NULL, producer, &producer_ids[i]) != 0) {
            perror("Failed to create producer thread");
            exit(EXIT_FAILURE);
        }
    }

    // Create consumer threads
    for (int i = 0; i < NUM_CONSUMERS; ++i) {
        consumer_ids[i] = i + 1;
        if (pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]) != 0) {
            perror("Failed to create consumer thread");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for producer threads to finish
    for (int i = 0; i < NUM_PRODUCERS; ++i) {
        pthread_join(producers[i], NULL);
    }

    // Wait for consumer threads to finish
    for (int i = 0; i < NUM_CONSUMERS; ++i) {
        pthread_join(consumers[i], NULL);
    }

    // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("All producers and consumers have finished.\n");
    return 0;
}