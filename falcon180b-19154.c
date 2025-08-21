//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the number of iterations each thread will execute
#define ITERATIONS 1000000

// Define the mutex and condition variables
pthread_mutex_t mutex;
pthread_cond_t condition;

// Define the shared variables
int shared_value = 0;
int finished_threads = 0;

// Define the thread function
void *thread_function(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Increment the number of finished threads
    finished_threads++;

    // Check if all threads have finished
    if (finished_threads == MAX_THREADS) {
        // Signal the condition variable
        pthread_cond_signal(&condition);
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Execute the iterations
    for (int i = 0; i < ITERATIONS; i++) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Increment the shared value
        shared_value++;

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    // Return NULL
    return NULL;
}

int main() {
    // Initialize the mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&condition, NULL);

    // Create the threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, NULL);
    }

    // Wait for all threads to finish
    pthread_mutex_lock(&mutex);
    while (finished_threads < MAX_THREADS) {
        pthread_cond_wait(&condition, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    // Print the shared value
    printf("Shared value: %d\n", shared_value);

    // Destroy the mutex and condition variables
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&condition);

    // Return 0
    return 0;
}