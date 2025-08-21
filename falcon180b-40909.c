//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 4

// Define the stack size for each thread
#define STACK_SIZE 1024

// Define the mutex
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the shared variable
int shared_var = 0;

// Define the function that will be executed by each thread
void *thread_func(void *arg) {
    int thread_id = *((int *) arg);
    printf("Thread %d started\n", thread_id);

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Increment the shared variable
    shared_var++;

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    printf("Thread %d finished\n", thread_id);
    return NULL;
}

// Define the main function
int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize the thread IDs
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
    }

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}