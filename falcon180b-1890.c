//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_SHARED_MEMORY 1000

// Shared memory
int shared_memory[MAX_SHARED_MEMORY];

// Semaphore
sem_t semaphore;

// Function prototypes
void *thread_func(void *arg);

int main() {
    int i, ret;

    // Initialize semaphore
    ret = sem_init(&semaphore, 0, 1);
    if (ret!= 0) {
        printf("Error initializing semaphore\n");
        exit(1);
    }

    // Create threads
    pthread_t threads[MAX_THREADS];
    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_create(&threads[i], NULL, thread_func, (void *)i);
        if (ret!= 0) {
            printf("Error creating thread %d\n", i);
            exit(1);
        }
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret!= 0) {
            printf("Error joining thread %d\n", i);
            exit(1);
        }
    }

    printf("All threads completed successfully\n");
    return 0;
}

void *thread_func(void *arg) {
    int thread_id = (int)arg;
    int i, j, ret;

    // Wait for semaphore
    ret = sem_wait(&semaphore);
    if (ret!= 0) {
        printf("Error waiting for semaphore in thread %d\n", thread_id);
        exit(1);
    }

    // Access shared memory
    for (i = 0; i < MAX_SHARED_MEMORY; i++) {
        shared_memory[i] = thread_id;
    }

    // Release semaphore
    ret = sem_post(&semaphore);
    if (ret!= 0) {
        printf("Error releasing semaphore in thread %d\n", thread_id);
        exit(1);
    }

    // Sleep for some time
    usleep(100000);

    return NULL;
}