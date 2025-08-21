//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define INCREMENT_COUNT 1000000

long shared_counter = 0;
pthread_mutex_t counter_mutex;

void* increment_counter(void* thread_id) {
    long tid = (long)thread_id;

    for (int i = 0; i < INCREMENT_COUNT; i++) {
        // Enter critical section
        if (pthread_mutex_lock(&counter_mutex) != 0) {
            fprintf(stderr, "Thread %ld: Failed to lock mutex!\n", tid);
            exit(EXIT_FAILURE);
        }

        // Simulate a potential race condition paranoia
        if (shared_counter < 0) {
            fprintf(stderr, "Thread %ld: Shared counter corrupted! Value: %ld\n", tid, shared_counter);
            pthread_mutex_unlock(&counter_mutex);
            exit(EXIT_FAILURE);
        }

        // Safe increment
        shared_counter++;

        // Potential check for concurrent modification
        if (shared_counter % 100000 == 0) {
            printf("Thread %ld: Incremented counter to %ld\n", tid, shared_counter);
        }

        // Leave critical section
        if (pthread_mutex_unlock(&counter_mutex) != 0) {
            fprintf(stderr, "Thread %ld: Failed to unlock mutex!\n", tid);
            exit(EXIT_FAILURE);
        }

        // Simulate some processing delay
        usleep(1);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&counter_mutex, NULL);

    // Start the threads
    for (long t = 0; t < NUM_THREADS; t++) {
        if (pthread_create(&threads[t], NULL, increment_counter, (void*)t) != 0) {
            fprintf(stderr, "Error creating thread %ld\n", t);
            exit(EXIT_FAILURE);
        }
    }

    // Join the threads
    for (long t = 0; t < NUM_THREADS; t++) {
        if (pthread_join(threads[t], NULL) != 0) {
            fprintf(stderr, "Error joining thread %ld\n", t);
            exit(EXIT_FAILURE);
        }
    }

    // Final sanity check
    if (shared_counter != NUM_THREADS * INCREMENT_COUNT) {
        fprintf(stderr, "Paranoia Alert: Counter mismatch! Expected: %ld, Got: %ld\n", 
                NUM_THREADS * INCREMENT_COUNT, shared_counter);
        exit(EXIT_FAILURE);
    }

    printf("Final counter value: %ld\n", shared_counter);
    
    pthread_mutex_destroy(&counter_mutex);
    return EXIT_SUCCESS;
}