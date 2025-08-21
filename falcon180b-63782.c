//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex lock
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// Condition variable
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

// Global variable to keep track of the number of threads waiting on the condition variable
int num_waiting = 0;

// Function to be executed by each thread
void *thread_function(void *arg) {
    int id = *(int *) arg;
    printf("Thread %d started\n", id);

    // Lock the mutex
    pthread_mutex_lock(&lock);

    // Increment the number of threads waiting on the condition variable
    num_waiting++;

    // Signal the main thread that a thread is waiting on the condition variable
    pthread_cond_signal(&condition);

    // Unlock the mutex
    pthread_mutex_unlock(&lock);

    // Wait for the main thread to signal that it's safe to proceed
    pthread_cond_wait(&condition, &lock);

    printf("Thread %d finished\n", id);

    // Unlock the mutex
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    pthread_t threads[5];
    int ids[5] = {1, 2, 3, 4, 5};

    // Create 5 threads
    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, thread_function, &ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}