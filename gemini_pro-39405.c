//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to signal when data is ready
pthread_cond_t cond;

// Shared data
int data = 0;

// Thread function to produce data
void *producer(void *arg) {
    while (1) {
        // Acquire the mutex
        pthread_mutex_lock(&mutex);

        // Wait for data to be consumed
        while (data != 0) {
            pthread_cond_wait(&cond, &mutex);
        }

        // Produce data
        data = rand() % 100;

        // Signal that data is ready
        pthread_cond_signal(&cond);

        // Release the mutex
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

// Thread function to consume data
void *consumer(void *arg) {
    while (1) {
        // Acquire the mutex
        pthread_mutex_lock(&mutex);

        // Wait for data to be produced
        while (data == 0) {
            pthread_cond_wait(&cond, &mutex);
        }

        // Consume data
        int temp = data;
        data = 0;

        // Signal that data has been consumed
        pthread_cond_signal(&cond);

        // Release the mutex
        pthread_mutex_unlock(&mutex);

        // Process data
        printf("Consumed data: %d\n", temp);
    }

    return NULL;
}

int main() {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create the producer and consumer threads
    pthread_t producer_thread, consumer_thread;
    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    // Join the threads
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}