//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 5

// Array of thread IDs
pthread_t threads[NUM_THREADS];

// Function to be executed by each thread
void *thread_func(void *arg) {
    int id = *(int *) arg;

    // Lock mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Print thread ID and wait for turn
    printf("Thread %d waiting for turn...\n", id);
    pthread_cond_wait(&cond, &mutex);

    // Critical section
    printf("Thread %d in critical section...\n", id);

    // Signal next thread and unlock mutex
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Array of thread arguments
    int args[NUM_THREADS] = {0, 1, 2, 3, 4};

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &args[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}