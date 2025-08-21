//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for synchronizing access to shared variables
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling between threads
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Shared variables
int shared_var1 = 0;
int shared_var2 = 0;

void* thread_func(void* arg) {
    int thread_id = *(int*) arg;

    printf("Thread %d started\n", thread_id);

    // Lock the mutex before accessing shared variables
    pthread_mutex_lock(&mutex);

    // Wait for a signal from another thread
    pthread_cond_wait(&cond, &mutex);

    // Access shared variables
    shared_var1 += thread_id;
    shared_var2 += thread_id;

    printf("Thread %d accessed shared variables\n", thread_id);

    // Signal to the next thread
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[5];
    int thread_ids[5] = {1, 2, 3, 4, 5};

    // Create threads
    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished\n");

    return 0;
}