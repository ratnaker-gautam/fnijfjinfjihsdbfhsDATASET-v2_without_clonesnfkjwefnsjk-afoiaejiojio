//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

// Mutex to protect shared data
pthread_mutex_t lock;

// Condition variable to signal when shared data is ready
pthread_cond_t cond;

// Shared data
int shared_data = 0;

// Thread function
void *thread_func(void *arg) {
    int thread_id = *(int *)arg;

    // Acquire the lock
    pthread_mutex_lock(&lock);

    // Wait for the shared data to be ready
    while (shared_data == 0) {
        pthread_cond_wait(&cond, &lock);
    }

    // Shared data is ready, print it
    printf("Thread %d: %d\n", thread_id, shared_data);

    // Release the lock
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(int argc, char **argv) {
    // Create threads
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Set the shared data
    pthread_mutex_lock(&lock);
    shared_data = 1;
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&lock);

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}