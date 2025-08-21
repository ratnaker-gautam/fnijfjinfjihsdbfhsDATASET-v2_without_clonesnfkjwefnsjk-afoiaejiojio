//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: post-apocalyptic
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define a mutex to protect shared resources
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

// Define a condition variable to signal when a resource is available
pthread_cond_t c = PTHREAD_COND_INITIALIZER;

// Define a boolean flag to indicate whether a resource is available
int resource_available = 0;

// Define a thread function that will produce a resource
void *producer(void *arg) {
    // Acquire the mutex
    pthread_mutex_lock(&m);

    // Wait until a resource is available
    while (!resource_available) {
        pthread_cond_wait(&c, &m);
    }

    // Produce a resource
    resource_available = 0;

    // Signal that a resource is available
    pthread_cond_signal(&c);

    // Release the mutex
    pthread_mutex_unlock(&m);

    return NULL;
}

// Define a thread function that will consume a resource
void *consumer(void *arg) {
    // Acquire the mutex
    pthread_mutex_lock(&m);

    // Wait until a resource is available
    while (!resource_available) {
        pthread_cond_wait(&c, &m);
    }

    // Consume a resource
    resource_available = 1;

    // Signal that a resource is available
    pthread_cond_signal(&c);

    // Release the mutex
    pthread_mutex_unlock(&m);

    return NULL;
}

int main() {
    // Declare a thread for the producer and a thread for the consumer
    pthread_t producer_thread;
    pthread_t consumer_thread;

    // Create the producer thread
    pthread_create(&producer_thread, NULL, producer, NULL);

    // Create the consumer thread
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    // Join the threads
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    return 0;
}