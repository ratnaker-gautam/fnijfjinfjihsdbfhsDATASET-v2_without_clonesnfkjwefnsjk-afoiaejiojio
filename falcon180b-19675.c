//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array to store thread IDs
pthread_t threads[MAX_THREADS];

// Function to be executed by each thread
void *thread_func(void *arg) {
    int id = *(int *) arg;

    printf("Thread %d started\n", id);

    // Wait for turn to enter critical section
    pthread_mutex_lock(&mutex);
    printf("Thread %d entered critical section\n", id);

    // Signal next thread to enter critical section
    pthread_cond_signal(&cond);

    // Release mutex and wait for other threads to finish
    pthread_mutex_unlock(&mutex);
    pthread_cond_wait(&cond, &mutex);

    printf("Thread %d exited critical section\n", id);

    return NULL;
}

int main() {
    int i;

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}