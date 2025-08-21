//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_SHARED_MEMORY 100

// Global shared memory
int shared_memory[MAX_SHARED_MEMORY];

// Mutex for shared memory
pthread_mutex_t shared_memory_mutex = PTHREAD_MUTEX_INITIALIZER;

// Semaphore for thread synchronization
sem_t thread_semaphore;

// Function to be executed by each thread
void *thread_function(void *arg) {
    int thread_id = *(int *) arg;
    int i;

    // Wait for the thread semaphore to be signaled
    sem_wait(&thread_semaphore);

    // Print thread ID and current time
    printf("Thread %d started at %ld\n", thread_id, time(NULL));

    // Perform some work on shared memory
    for (i = thread_id * MAX_SHARED_MEMORY / MAX_THREADS;
         i < (thread_id + 1) * MAX_SHARED_MEMORY / MAX_THREADS;
         i++) {
        shared_memory[i] = thread_id;
    }

    // Signal the thread semaphore to release other threads
    sem_post(&thread_semaphore);

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    // Initialize semaphore with 0 threads signaled
    sem_init(&thread_semaphore, 0, 0);

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    // Wait for all threads to finish
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print shared memory
    printf("Shared memory:\n");
    for (i = 0; i < MAX_SHARED_MEMORY; i++) {
        printf("%d ", shared_memory[i]);
    }
    printf("\n");

    return 0;
}