//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 5

// Define the stack size for each thread
#define STACK_SIZE (1024 * 1024)

// Define the mutex variable
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the shared variable
int shared_var = 0;

// Define the thread function
void *thread_func(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Increment the shared variable
    shared_var++;

    // Print the current value of the shared variable
    printf("Shared variable: %d\n", shared_var);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Exit the thread
    return NULL;
}

int main() {
    // Initialize the threads array
    pthread_t threads[NUM_THREADS];

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}