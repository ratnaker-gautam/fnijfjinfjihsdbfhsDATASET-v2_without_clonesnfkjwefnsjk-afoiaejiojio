//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 5

// Thread data structure
typedef struct {
    int id;
    int sum;
} thread_data_t;

// Function executed by each thread
void *sum_thread(void *arg) {
    int id = *(int *) arg;
    int sum = 0;

    // Lock mutex before updating sum
    pthread_mutex_lock(&mutex);

    // Add id to sum
    sum += id;

    // Signal other threads waiting on condition variable
    pthread_cond_broadcast(&cond);

    // Unlock mutex
    pthread_mutex_unlock(&mutex);

    // Print thread id and sum
    printf("Thread %d computed sum: %d\n", id, sum);

    return NULL;
}

int main() {
    // Create threads
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {1, 2, 3, 4, 5};
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &ids[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}