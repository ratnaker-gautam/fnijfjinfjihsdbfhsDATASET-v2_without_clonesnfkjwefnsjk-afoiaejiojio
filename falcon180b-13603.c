//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array to store thread IDs
pthread_t threads[NUM_THREADS];

// Function to be executed by each thread
void *thread_func(void *arg) {
    int id = *(int *) arg;

    printf("Thread %d started\n", id);

    // Lock the mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Wait for all threads to enter critical section
    pthread_cond_wait(&cond, &mutex);

    printf("Thread %d is in critical section\n", id);

    // Unlock the mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    int i;
    int ids[NUM_THREADS] = {1, 2, 3, 4, 5};

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Wait for all threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}