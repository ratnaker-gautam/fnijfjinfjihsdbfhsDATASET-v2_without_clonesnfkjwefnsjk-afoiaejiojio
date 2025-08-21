//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_ITEMS 100
#define NUM_PRODUCERS 5
#define NUM_CONSUMERS 5

// Shared variables
int buffer[NUM_ITEMS];
int in = 0;
int out = 0;
sem_t full;
sem_t empty;
pthread_mutex_t mutex;

// Producer thread
void *producer(void *arg)
{
    while (1)
    {
        // Produce an item
        int item = rand() % 100;

        // Wait for the buffer to have space
        sem_wait(&empty);

        // Lock the buffer
        pthread_mutex_lock(&mutex);

        // Add the item to the buffer
        buffer[in] = item;
        in = (in + 1) % NUM_ITEMS;

        // Unlock the buffer
        pthread_mutex_unlock(&mutex);

        // Signal that the buffer is not empty
        sem_post(&full);
    }

    return NULL;
}

// Consumer thread
void *consumer(void *arg)
{
    while (1)
    {
        // Wait for the buffer to have an item
        sem_wait(&full);

        // Lock the buffer
        pthread_mutex_lock(&mutex);

        // Remove the item from the buffer
        int item = buffer[out];
        out = (out + 1) % NUM_ITEMS;

        // Unlock the buffer
        pthread_mutex_unlock(&mutex);

        // Signal that the buffer is not full
        sem_post(&empty);

        // Consume the item
        printf("Consumed item %d\n", item);
    }

    return NULL;
}

int main()
{
    // Initialize semaphores
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, NUM_ITEMS);

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Create producer threads
    pthread_t producer_threads[NUM_PRODUCERS];
    for (int i = 0; i < NUM_PRODUCERS; i++)
    {
        pthread_create(&producer_threads[i], NULL, producer, NULL);
    }

    // Create consumer threads
    pthread_t consumer_threads[NUM_CONSUMERS];
    for (int i = 0; i < NUM_CONSUMERS; i++)
    {
        pthread_create(&consumer_threads[i], NULL, consumer, NULL);
    }

    // Join all threads
    for (int i = 0; i < NUM_PRODUCERS; i++)
    {
        pthread_join(producer_threads[i], NULL);
    }
    for (int i = 0; i < NUM_CONSUMERS; i++)
    {
        pthread_join(consumer_threads[i], NULL);
    }

    // Destroy semaphores and mutex
    sem_destroy(&full);
    sem_destroy(&empty);
    pthread_mutex_destroy(&mutex);

    return 0;
}