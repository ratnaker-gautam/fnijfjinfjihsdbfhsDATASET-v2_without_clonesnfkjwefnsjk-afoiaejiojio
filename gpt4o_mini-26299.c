//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define INCREASE_COUNT 100000

// Shared variable
long long counter = 0;

// Mutex for synchronizing access to the shared variable
pthread_mutex_t counter_mutex;

// Function for the thread to execute
void* increment_counter(void* thread_id) {
    long id = (long) thread_id;
    for (int i = 0; i < INCREASE_COUNT; i++) {
        pthread_mutex_lock(&counter_mutex);
        // Critical section
        counter++;
        pthread_mutex_unlock(&counter_mutex);
    }
    printf("Thread %ld finished.\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&counter_mutex, NULL); // Initialize the mutex

    // Create threads
    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, increment_counter, (void*)i)) {
            fprintf(stderr, "Error creating thread %ld\n", i);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL)) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return 2;
        }
    }

    printf("Final counter value: %lld\n", counter);

    pthread_mutex_destroy(&counter_mutex); // Clean up the mutex
    return 0;
}