//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to wait for data to be available
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Shared data
int data = 0;

// Thread function to produce data
void *producer(void *args) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Produce data
        data++;

        // Signal that data is available
        pthread_cond_signal(&cond);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for a while
        sleep(1);
    }

    return NULL;
}

// Thread function to consume data
void *consumer(void *args) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for data to be available
        pthread_cond_wait(&cond, &mutex);

        // Consume data
        printf("Consumed data: %d\n", data);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    // Create producer thread
    pthread_t producer_thread;
    pthread_create(&producer_thread, NULL, producer, NULL);

    // Create consumer thread
    pthread_t consumer_thread;
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    // Join the threads
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    return 0;
}