//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 4

// Define the stack size for each thread
#define STACK_SIZE 1024

// Define the mutex and condition variables
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Define the shared data
int shared_data = 0;

// Define the thread function
void *thread_func(void *arg) {
    int id = *(int *) arg;
    int count = 0;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Increment the shared data
    shared_data++;

    // Signal the next thread
    pthread_cond_signal(&cond);

    // Wait for the previous thread to finish
    pthread_cond_wait(&cond, &mutex);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Print the thread ID and count
    printf("Thread %d executed %d times\n", id, count);

    return NULL;
}

// Define the main function
int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {0, 1, 2, 3};

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}