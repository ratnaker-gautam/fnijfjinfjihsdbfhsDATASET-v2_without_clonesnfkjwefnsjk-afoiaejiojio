//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define NUM_THREADS 5
#define INCREMENT_COUNT 100000

pthread_mutex_t counter_mutex;
long long counter = 0;
bool is_initialized = false;

void initialize_mutex() {
    if (!is_initialized) {
        pthread_mutex_init(&counter_mutex, NULL);
        is_initialized = true;
        printf("Mutex initialized successfully.\n");
    } else {
        printf("Mutex already initialized, proceeding...\n");
    }
}

void cleanup_mutex() {
    if (is_initialized) {
        pthread_mutex_destroy(&counter_mutex);
        is_initialized = false;
        printf("Mutex destroyed and cleaned up.\n");
    } else {
        printf("Mutex was not initialized, no need for cleanup!\n");
    }
}

void *increment_counter(void *threadid) {
    long tid = (long) threadid;
    printf("Thread %ld: starting...\n", tid);
    
    for (int i = 0; i < INCREMENT_COUNT; ++i) {
        pthread_mutex_lock(&counter_mutex);
        
        // Ensure we're in a valid state
        if (!is_initialized) {
            printf("Thread %ld: Mutex not initialized, exiting!\n", tid);
            pthread_mutex_unlock(&counter_mutex);
            pthread_exit(NULL);
        }

        // Increment the shared counter
        counter++;
        
        pthread_mutex_unlock(&counter_mutex);
        
        // To simulate some work and paranoia
        usleep(rand() % 100);
    }

    printf("Thread %ld: finished incrementing!\n", tid);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    srand(time(NULL));  // Initialize random seed

    initialize_mutex();
    
    // Create threads
    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, increment_counter, (void *)i) != 0) {
            fprintf(stderr, "Error creating thread %ld\n", i);
            cleanup_mutex();
            exit(EXIT_FAILURE);
        }
        printf("Main: created thread %ld\n", i);
    }

    // Wait for threads to finish
    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread %ld\n", i);
            cleanup_mutex();
            exit(EXIT_FAILURE);
        }
        printf("Main: thread %ld joined\n", i);
    }

    cleanup_mutex();

    // Output final counter value
    printf("Final counter value: %lld\n", counter);
    return 0;
}