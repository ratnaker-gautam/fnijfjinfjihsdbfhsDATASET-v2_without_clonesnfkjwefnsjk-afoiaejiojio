//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 10

// Define the size of the shared buffer
#define BUFFER_SIZE 100

// Define the mutex and condition variables
pthread_mutex_t mutex;
pthread_cond_t cv;

// Define the shared buffer
char buffer[BUFFER_SIZE];

// Function to be executed by each thread
void *thread_func(void *arg) {
    // Get the thread ID
    int thread_id = *(int *) arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait for the previous thread to finish writing
    pthread_cond_wait(&cv, &mutex);

    // Write to the buffer
    int i = 0;
    while (i < BUFFER_SIZE) {
        printf("Thread %d writing to buffer: %c\n", thread_id, 'A' + i);
        buffer[i] = 'A' + i;
        i++;
    }

    // Signal the next thread
    pthread_cond_signal(&cv);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cv, NULL);

    // Create the threads
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cv);

    return 0;
}