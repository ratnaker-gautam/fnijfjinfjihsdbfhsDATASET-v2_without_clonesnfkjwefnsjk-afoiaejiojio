//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_STACK_SIZE 1024

// Global data shared by all threads
int shared_data = 0;

// Mutex for synchronizing access to shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling threads
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array of thread IDs
pthread_t threads[MAX_THREADS];

// Function executed by each thread
void *thread_func(void *arg) {
    // Lock the mutex to synchronize access to shared data
    pthread_mutex_lock(&mutex);

    // Increment the shared data and signal the main thread
    shared_data++;
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Exit the thread
    return NULL;
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create the specified number of threads
    int num_threads = rand() % MAX_THREADS + 1;
    for (int i = 0; i < num_threads; i++) {
        // Create a new thread
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    // Wait for all threads to signal
    for (int i = 0; i < num_threads; i++) {
        // Lock the mutex to wait for a signal
        pthread_mutex_lock(&mutex);

        // Wait for a signal from a thread
        pthread_cond_wait(&cond, &mutex);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    // Print the final value of shared data
    printf("Shared data: %d\n", shared_data);

    // Exit the program
    return 0;
}