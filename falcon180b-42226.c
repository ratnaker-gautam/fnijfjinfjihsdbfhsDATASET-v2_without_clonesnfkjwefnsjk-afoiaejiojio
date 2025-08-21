//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for protecting shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling threads
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Shared data between threads
int shared_data = 0;

// Function executed by each thread
void* thread_func(void* arg) {
    // Lock the mutex before accessing shared data
    pthread_mutex_lock(&mutex);

    // Check if the shared data is equal to 0
    while (shared_data == 0) {
        // If it is, wait on the condition variable
        pthread_cond_wait(&cond, &mutex);
    }

    // Decrement the shared data and print the current value
    shared_data--;
    printf("Thread %lu decremented shared_data to %d\n", (unsigned long) pthread_self(), shared_data);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Signal the next thread waiting on the condition variable
    pthread_cond_signal(&cond);

    return NULL;
}

int main() {
    int num_threads = 5;
    pthread_t threads[num_threads];

    // Create the specified number of threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}