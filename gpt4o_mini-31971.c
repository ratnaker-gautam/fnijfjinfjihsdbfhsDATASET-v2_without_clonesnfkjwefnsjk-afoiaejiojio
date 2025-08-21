//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define INCREMENTS 10000

// Shared counter and mutex for synchronization
volatile long shared_counter = 0;
pthread_mutex_t counter_mutex;

// Function to be executed by each thread
void *increment_counter(void *threadid) {
    long tid = (long)threadid;
    for (int i = 0; i < INCREMENTS; i++) {
        // Lock the mutex before accessing the shared counter
        pthread_mutex_lock(&counter_mutex);
        shared_counter++;
        // Unlock the mutex after finishing the increment operation
        pthread_mutex_unlock(&counter_mutex);
    }
    printf("Thread %ld finished incrementing.\n", tid);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&counter_mutex, NULL);

    // Create threads
    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, increment_counter, (void *)i)) {
            fprintf(stderr, "Error creating thread %ld\n", i);
            return 1;
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print final value of shared counter
    printf("Final count: %ld\n", shared_counter);

    // Clean up mutex
    pthread_mutex_destroy(&counter_mutex);
    return 0;
}