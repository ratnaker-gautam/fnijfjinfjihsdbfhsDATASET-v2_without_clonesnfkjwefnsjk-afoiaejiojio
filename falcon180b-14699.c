//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the stack size for each thread
#define STACK_SIZE 1024

// Define the mutex for synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the condition variable for synchronization
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

// Define the array of threads
pthread_t threads[MAX_THREADS];

// Define the function for each thread
void *thread_function(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait for the condition variable to be signaled
    pthread_cond_wait(&condition, &mutex);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Print the thread ID
    printf("Thread %ld has finished\n", (long int) pthread_self());

    // Exit the thread
    return NULL;
}

// Define the main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the threads
    int i;
    for (i = 0; i < MAX_THREADS; i++) {
        // Set the argument for the thread
        int arg = rand() % 100;

        // Create the thread
        pthread_create(&threads[i], NULL, thread_function, (void *) arg);

        // Sleep for a random amount of time
        usleep(rand() % 100000);
    }

    // Signal the condition variable
    pthread_cond_broadcast(&condition);

    // Wait for the threads to finish
    for (i = 0; i < MAX_THREADS; i++) {
        // Join the thread
        pthread_join(threads[i], NULL);
    }

    // Exit the program
    return 0;
}