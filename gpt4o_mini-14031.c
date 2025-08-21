//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_ITEMS 10

int buffer[MAX_ITEMS];
int count = 0; // Number of items in the buffer
pthread_mutex_t mutex;
pthread_cond_t full;
pthread_cond_t empty;

void* producer(void* param) {
    int thread_id = *(int*)param;

    for (int i = 0; i < 10; i++) {
        sleep(rand() % 2); // Simulate variable production time

        pthread_mutex_lock(&mutex);

        while (count == MAX_ITEMS) {
            pthread_cond_wait(&full, &mutex);
        }

        // Produce an item
        buffer[count] = rand() % 100;
        printf("Producer %d produced %d\n", thread_id, buffer[count]);
        count++;

        pthread_cond_signal(&empty);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

void* consumer(void* param) {
    int thread_id = *(int*)param;

    for (int i = 0; i < 10; i++) {
        sleep(rand() % 2); // Simulate variable consumption time

        pthread_mutex_lock(&mutex);

        while (count == 0) {
            pthread_cond_wait(&empty, &mutex);
        }

        // Consume an item
        int item = buffer[count - 1];
        count--;
        printf("Consumer %d consumed %d\n", thread_id, item);

        pthread_cond_signal(&full);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    pthread_t producers[NUM_THREADS];
    pthread_t consumers[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    srand(time(NULL)); // Seed the random number generator

    // Initialize mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&full, NULL);
    pthread_cond_init(&empty, NULL);

    // Create producer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&producers[i], NULL, producer, &thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating producer thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Create consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&consumers[i], NULL, consumer, &thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating consumer thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for all producer threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Wait for all consumer threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&full);
    pthread_cond_destroy(&empty);

    printf("All threads have finished.\n");

    return EXIT_SUCCESS;
}