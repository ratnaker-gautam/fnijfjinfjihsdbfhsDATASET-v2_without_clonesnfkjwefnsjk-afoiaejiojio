//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Data to be shared between threads
int shared_data = 0;

// Function to be executed by each thread
void *thread_func(void *arg) {
    int id = *(int *) arg;

    // Lock mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Increment shared data
    shared_data++;

    // Print thread ID and updated shared data
    printf("Thread %d: Shared data is now %d\n", id, shared_data);

    // Signal other threads waiting on condition variable
    pthread_cond_signal(&cond);

    // Unlock mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}