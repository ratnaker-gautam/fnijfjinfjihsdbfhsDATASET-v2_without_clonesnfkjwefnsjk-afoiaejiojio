//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 10

// Define the size of the shared data array
#define DATA_SIZE 100

// Define the mutex for locking the shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the shared data array
int shared_data[DATA_SIZE];

// Define the thread function
void* thread_func(void* arg) {
    // Get the thread ID
    int thread_id = *((int*) arg);

    // Loop through the shared data array
    for (int i = 0; i < DATA_SIZE; i++) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Add the thread ID to the shared data
        shared_data[i] += thread_id;

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for a random number of milliseconds
        usleep(rand() % 1000);
    }

    // Exit the thread
    return NULL;
}

// Define the main function
int main() {
    // Initialize the shared data array
    for (int i = 0; i < DATA_SIZE; i++) {
        shared_data[i] = 0;
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final shared data array
    printf("Shared data:\n");
    for (int i = 0; i < DATA_SIZE; i++) {
        printf("%d ", shared_data[i]);
    }
    printf("\n");

    // Exit the program
    return 0;
}