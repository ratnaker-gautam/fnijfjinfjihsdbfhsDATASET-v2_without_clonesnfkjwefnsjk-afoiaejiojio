//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array to store thread IDs
pthread_t threads[NUM_THREADS];

// Function to be executed by each thread
void *thread_func(void *arg) {
    int thread_id = *(int *) arg;

    // Lock the mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Notify other threads that this thread is ready
    pthread_cond_signal(&cond);

    // Wait for all other threads to enter critical section
    pthread_cond_wait(&cond, &mutex);

    // Execute critical section
    printf("Thread %d is in critical section\n", thread_id);

    // Unlock the mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    int i;

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}