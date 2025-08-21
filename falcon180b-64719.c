//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling threads
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Data to be processed by threads
int data[100];

// Function executed by each thread
void *thread_func(void *arg) {
    int id = *(int *) arg;
    int sum = 0;

    // Lock mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Process data
    for (int i = id * 10; i < (id + 1) * 10 && i < 100; i++) {
        sum += data[i];
    }

    // Signal main thread that a thread has finished
    pthread_cond_signal(&cond);

    // Unlock mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    return (void *) sum;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    void *results[NUM_THREADS];

    // Initialize data
    for (int i = 0; i < 100; i++) {
        data[i] = i;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Join threads and collect results
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], &results[i]);
        printf("Thread %d computed sum: %d\n", ids[i], *(int *) results[i]);
    }

    return 0;
}