//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_VALUE 1000000

// Global variables for synchronization
pthread_mutex_t mutex;
pthread_cond_t cond;

int values[NUM_THREADS];
int next_value = 1;
int current_thread = 0;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;

    pthread_mutex_lock(&mutex);
    while (next_value <= MAX_VALUE) {
        if (next_value == values[thread_id]) {
            printf("Thread %d generated value %d\n", thread_id, next_value);
            next_value++;
        } else {
            pthread_cond_wait(&cond, &mutex);
        }
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    // Initialize synchronization objects
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    // Wait for threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy synchronization objects
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}