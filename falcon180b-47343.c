//Falcon-180B DATASET v1.0 Category: Error handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Flag to indicate if all threads have completed
int all_threads_completed = 0;

// Function to be executed by each thread
void *thread_func(void *arg) {
    int thread_id = *(int *) arg;

    printf("Thread %d started...\n", thread_id);

    // Simulate some work
    for (int i = 0; i < 1000000; i++) {
        if (i % 100000 == 0) {
            printf("Thread %d: %d iterations completed...\n", thread_id, i);
        }
    }

    // Signal main thread that this thread has completed
    pthread_mutex_lock(&mutex);
    all_threads_completed++;
    printf("Thread %d completed...\n", thread_id);
    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Wait for all threads to complete
    pthread_mutex_lock(&mutex);
    while (all_threads_completed < NUM_THREADS) {
        printf("Waiting for threads to complete...\n");
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    printf("All threads completed...\n");

    return 0;
}