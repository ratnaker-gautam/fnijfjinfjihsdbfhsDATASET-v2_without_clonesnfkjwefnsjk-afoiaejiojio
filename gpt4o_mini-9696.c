//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define NUM_THREADS 5
#define NUM_ITERATIONS 10

// Shared resource
int shared_counter = 0;
sem_t semaphore;

// Function to simulate the worker thread's task
void* worker(void* thread_id) {
    long tid = (long)thread_id;
    
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        // Wait on the semaphore
        sem_wait(&semaphore);

        // Critical section
        printf("Thread %ld: Incrementing shared_counter (current value: %d)\n", tid, shared_counter);
        shared_counter++;
        printf("Thread %ld: shared_counter after increment: %d\n", tid, shared_counter);

        // Signal the semaphore
        sem_post(&semaphore);
        
        // Simulate some work with sleep
        usleep(rand() % 1000);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    sem_init(&semaphore, 0, 1); // Initialize semaphore for mutual exclusion

    // Create threads
    for (long i = 0; i < NUM_THREADS; i++) {
        printf("Creating thread %ld\n", i);
        if (pthread_create(&threads[i], NULL, worker, (void*)i)) {
            fprintf(stderr, "Error creating thread %ld\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL)) {
            fprintf(stderr, "Error joining thread %ld\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Clean up and exit
    sem_destroy(&semaphore);
    printf("Final value of shared_counter: %d\n", shared_counter);
    printf("All threads completed successfully.\n");
    return 0;
}