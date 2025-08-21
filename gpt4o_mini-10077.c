//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define INCREMENTS 1000000

pthread_mutex_t counter_mutex; // Mutex to protect the shared counter
long long shared_counter = 0;  // Shared counter

// Function executed by each thread
void *increment_counter(void *thread_id) {
    long tid = (long)thread_id;

    for (int i = 0; i < INCREMENTS; i++) {
        // Lock the mutex before modifying the shared counter
        pthread_mutex_lock(&counter_mutex);
        shared_counter++; // Increment the counter
        pthread_mutex_unlock(&counter_mutex); // Unlock the mutex
    }

    printf("Thread %ld completed increments.\n", tid);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&counter_mutex, NULL); // Initialize the mutex

    // Create threads
    for (long t = 0; t < NUM_THREADS; t++) {
        if (pthread_create(&threads[t], NULL, increment_counter, (void *)t)) {
            fprintf(stderr, "Error creating thread %ld\n", t);
            exit(EXIT_FAILURE);
        }
    }

    // Join threads
    for (long t = 0; t < NUM_THREADS; t++) {
        if (pthread_join(threads[t], NULL)) {
            fprintf(stderr, "Error joining thread %ld\n", t);
            exit(EXIT_FAILURE);
        }
    }

    // Print final result
    printf("Final counter value: %lld\n", shared_counter);

    pthread_mutex_destroy(&counter_mutex); // Clean up the mutex
    return 0;
}