//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 5

// Array of thread IDs
pthread_t threads[NUM_THREADS];

// Function executed by each thread
void* thread_func(void* arg) {
    // Get the thread ID
    int id = *(int*) arg;

    // Print a message
    printf("Thread %d started.\n", id);

    // Wait for the previous thread to finish
    pthread_mutex_lock(&mutex);
    int prev_id = id - 1;
    if (prev_id >= 0) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    // Print another message
    printf("Thread %d finished.\n", id);

    return NULL;
}

int main() {
    // Create the threads
    int ids[NUM_THREADS] = {0, 1, 2, 3, 4};
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}