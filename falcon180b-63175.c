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

// Data to be shared among threads
int shared_data = 0;

// Function to be executed by each thread
void *thread_func(void *arg) {
    int thread_id = *((int *) arg);

    printf("Thread %d started\n", thread_id);

    // Lock the mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Increment shared data
    shared_data++;

    // Signal other threads waiting on condition variable
    pthread_cond_signal(&cond);

    // Unlock the mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    printf("Thread %d finished\n", thread_id);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {1, 2, 3, 4, 5};

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Shared data: %d\n", shared_data);

    return 0;
}