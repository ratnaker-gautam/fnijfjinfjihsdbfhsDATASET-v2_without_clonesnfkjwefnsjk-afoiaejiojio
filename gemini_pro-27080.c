//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: realistic
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_THREADS 5

// Mutex to protect access to shared data
pthread_mutex_t mutex;

// Shared data
int counter = 0;

// Thread function
void *increment_counter(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Increment the shared data
    counter++;

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create a thread pool
    pthread_t threads[NUM_THREADS];

    // Create threads and have them increment the counter
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_counter, NULL);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Print the final value of the shared data
    printf("Final value of counter: %d\n", counter);

    return 0;
}