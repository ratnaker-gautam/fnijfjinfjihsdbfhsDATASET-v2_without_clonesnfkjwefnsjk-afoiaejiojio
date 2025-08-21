//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 5

// Function to be executed by each thread
void* thread_function(void* arg) {
    int id = *(int*) arg;
    printf("Thread %d started...\n", id);

    // Lock the mutex before waiting on the condition variable
    pthread_mutex_lock(&mutex);

    // Wait for the condition variable to be signaled
    pthread_cond_wait(&condition, &mutex);

    // Unlock the mutex after waiting on the condition variable
    pthread_mutex_unlock(&mutex);

    printf("Thread %d finished.\n", id);
    return NULL;
}

// Main function
int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {1, 2, 3, 4, 5};

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &ids[i]);
    }

    // Signal the condition variable to wake up the threads
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cond_signal(&condition);
    }
    pthread_mutex_unlock(&mutex);

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}