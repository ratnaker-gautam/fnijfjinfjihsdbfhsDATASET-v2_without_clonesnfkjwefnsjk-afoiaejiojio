//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread synchronization
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

// Global variable to keep track of the number of threads waiting
int num_threads_waiting = 0;

// Function to be executed by each thread
void* thread_function(void* arg) {
    // Lock the mutex before entering the critical section
    pthread_mutex_lock(&mutex);

    // Increment the number of threads waiting
    num_threads_waiting++;

    // Unlock the mutex after leaving the critical section
    pthread_mutex_unlock(&mutex);

    // Wait for the condition variable to be signaled
    pthread_cond_wait(&condition, &mutex);

    // Decrement the number of threads waiting
    num_threads_waiting--;

    // Unlock the mutex after leaving the critical section
    pthread_mutex_unlock(&mutex);

    // Exit the thread
    return NULL;
}

int main() {
    int num_threads = 5;
    pthread_t threads[num_threads];

    // Create the threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}