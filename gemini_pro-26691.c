//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 4

// Global variables
int shared_variable = 0;
sem_t semaphore;

// Thread function
void *thread_function(void *arg) {
    // Get the thread ID
    int thread_id = (int) arg;

    // Perform bitwise operations on the shared variable
    while (1) {
        // Wait for the semaphore
        sem_wait(&semaphore);

        // Perform bitwise operations on the shared variable
        shared_variable |= thread_id;
        shared_variable ^= thread_id;
        shared_variable &= thread_id;

        // Signal the semaphore
        sem_post(&semaphore);

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the semaphore
    sem_init(&semaphore, 0, 1);

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) i);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&semaphore);

    // Print the final value of the shared variable
    printf("Final value of shared variable: %d\n", shared_variable);

    return 0;
}