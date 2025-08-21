//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex lock
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 5

// Thread data structure
typedef struct {
    int tid;
    int count;
} thread_data_t;

// Function executed by each thread
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int tid = data->tid;
    int count = data->count;

    printf("Thread %d started\n", tid);

    // Lock mutex
    pthread_mutex_lock(&mutex);

    // Increment global count
    int global_count = 0;
    while (global_count < count) {
        printf("Thread %d is waiting...\n", tid);
        pthread_cond_wait(&cond, &mutex);
    }

    printf("Thread %d finished\n", tid);

    // Unlock mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].tid = i;
        data[i].count = 10; // Number of iterations for each thread
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}