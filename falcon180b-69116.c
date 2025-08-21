//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_STACK_SIZE 1024 * 1024 // 1MB

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array of thread IDs
pthread_t threads[MAX_THREADS];

// Function to be executed by each thread
void *thread_func(void *arg) {
    int id = *(int *) arg;
    printf("Thread %d started\n", id);

    // Wait for turn to enter critical section
    pthread_mutex_lock(&mutex);
    printf("Thread %d entered critical section\n", id);

    // Release mutex to allow other threads to enter critical section
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    int i;
    pthread_attr_t attr;

    // Initialize thread attributes
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, MAX_STACK_SIZE);

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], &attr, thread_func, (void *) &i);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}