//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Function to be executed by each thread
void *thread_func(void *arg) {
    int thread_id = *(int *) arg;

    printf("Thread %d: Waiting for turn...\n", thread_id);

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Notify the main thread that a thread is waiting
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Wait for the main thread to give permission
    pthread_cond_wait(&cond, &mutex);

    printf("Thread %d: Executing...\n", thread_id);

    // Critical section
    sleep(1);

    printf("Thread %d: Done.\n", thread_id);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}