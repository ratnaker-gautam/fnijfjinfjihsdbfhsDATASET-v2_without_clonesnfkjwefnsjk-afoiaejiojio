//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex used to synchronize access to shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable used to signal threads
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads to create
#define NUM_THREADS 10

// Data shared among all threads
int shared_data = 0;

// Function executed by each thread
void *thread_func(void *arg) {
    // Lock the mutex to ensure exclusive access to shared data
    pthread_mutex_lock(&mutex);

    // Increment the shared data
    shared_data++;

    // Signal the main thread that a thread has finished
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Exit the thread
    return NULL;
}

int main() {
    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    // Wait for all threads to finish
    int count = 0;
    while (count < NUM_THREADS) {
        pthread_cond_wait(&cond, &mutex);
        count++;
    }

    // Print the final value of shared_data
    printf("Shared data: %d\n", shared_data);

    // Exit the program
    return 0;
}