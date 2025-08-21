//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define mutex and condition variable
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Define number of threads
#define NUM_THREADS 5

// Define thread data structure
typedef struct thread_data {
    int id;
} ThreadData;

// Define thread function
void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int id = data->id;

    // Lock mutex
    pthread_mutex_lock(&mutex);

    // Wait for turn
    printf("Thread %d waiting for turn...\n", id);
    pthread_cond_wait(&cond, &mutex);

    // Do some work
    printf("Thread %d doing some work...\n", id);

    // Signal next thread
    pthread_cond_signal(&cond);

    // Unlock mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}