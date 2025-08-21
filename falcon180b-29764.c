//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling between threads
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 5

// Function executed by each thread
void *thread_func(void *arg) {
    int id = *(int *) arg;
    printf("Thread %d started\n", id);

    // Lock the mutex before entering critical section
    pthread_mutex_lock(&mutex);
    printf("Thread %d entered critical section\n", id);

    // Signal the main thread that a thread has entered the critical section
    pthread_cond_signal(&cond);

    // Sleep for some time to simulate work being done
    sleep(1);

    // Unlock the mutex after exiting critical section
    pthread_mutex_unlock(&mutex);
    printf("Thread %d exited critical section\n", id);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {1, 2, 3, 4, 5};

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Wait for threads to signal
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cond_wait(&cond, &mutex);
        printf("Main thread notified by thread %d\n", ids[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}