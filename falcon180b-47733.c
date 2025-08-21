//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array of thread IDs
pthread_t threads[NUM_THREADS];

// Function executed by each thread
void *thread_function(void *arg) {
    int id = *(int *) arg;
    printf("Thread %d started\n", id);

    // Wait for turn to enter critical section
    pthread_mutex_lock(&mutex);
    printf("Thread %d entered critical section\n", id);

    // Notify next thread that it can enter critical section
    pthread_cond_signal(&cond);

    // Release mutex and wait for turn to exit critical section
    pthread_mutex_unlock(&mutex);
    pthread_cond_wait(&cond, &mutex);

    printf("Thread %d exited critical section\n", id);
    return NULL;
}

int main() {
    int i;
    pthread_t thread_id;

    // Create threads
    for(i=0; i<NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *)&i);
        printf("Thread %d created\n", i);
    }

    // Wait for all threads to finish
    for(i=0; i<NUM_THREADS; i++) {
        pthread_join(threads[i], &thread_id);
        printf("Thread %d joined\n", i);
    }

    return 0;
}