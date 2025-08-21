//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int shared_variable = 0;

// Function to be executed by each thread
void *thread_function(void *arg) {
    int tid = *(int *) arg;
    int i;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait for turn
    for (i = 0; i < tid; i++) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Critical section
    shared_variable++;

    // Signal next thread
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    int i, num_threads = 5;
    pthread_t threads[num_threads];

    // Create threads
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Shared variable: %d\n", shared_variable);

    return 0;
}