//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

// Constants
#define NUM_THREADS 5
#define BUFFER_SIZE 10

// Shared buffer
int buffer[BUFFER_SIZE];
int count = 0;

// Mutex and condition variables
pthread_mutex_t mutex;
pthread_cond_t full;
pthread_cond_t empty;

// Function prototypes
void* producer(void* param);
void* consumer(void* param);

// Main function
int main(int argc, char* argv[]) {
    pthread_t producers[NUM_THREADS], consumers[NUM_THREADS];
    int i, rc;

    // Initialize mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&full, NULL);
    pthread_cond_init(&empty, NULL);

    // Create producer threads
    for(i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&producers[i], NULL, producer, NULL);
        if(rc) {
            fprintf(stderr, "Error: Unable to create producer thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    // Create consumer threads
    for(i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&consumers[i], NULL, consumer, NULL);
        if(rc) {
            fprintf(stderr, "Error: Unable to create consumer thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    // Join producer threads
    for(i = 0; i < NUM_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Join consumer threads
    for(i = 0; i < NUM_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Clean up mutex and condition variables
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&full);
    pthread_cond_destroy(&empty);

    return 0;
}

// Producer function
void* producer(void* param) {
    int produced_item;
    while(1) {
        produced_item = rand() % 100; // Produce a random item
        pthread_mutex_lock(&mutex);

        while(count == BUFFER_SIZE) {
            // Buffer is full, wait
            pthread_cond_wait(&full, &mutex);
        }

        // Add item to buffer
        buffer[count++] = produced_item;
        printf("Producer: Produced %d, Buffer Size: %d\n", produced_item, count);

        // Notify consumers if buffer is not empty
        pthread_cond_signal(&empty);
        pthread_mutex_unlock(&mutex);

        // Sleep to simulate work
        usleep(200000);
    }
}

// Consumer function
void* consumer(void* param) {
    int consumed_item;
    while(1) {
        pthread_mutex_lock(&mutex);

        while(count == 0) {
            // Buffer is empty, wait
            pthread_cond_wait(&empty, &mutex);
        }

        // Remove item from buffer
        consumed_item = buffer[--count];
        printf("Consumer: Consumed %d, Buffer Size: %d\n", consumed_item, count);

        // Notify producers that buffer is not full
        pthread_cond_signal(&full);
        pthread_mutex_unlock(&mutex);

        // Sleep to simulate work
        usleep(300000);
    }
}