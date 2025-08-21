//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_THREADS 5
#define MAX_COUNT 100

pthread_mutex_t mutex;

// A shared array that threads will use
int shared_array[MAX_COUNT];

// Function to be executed by each thread
void* thread_function(void* thread_id) {
    long tid = (long)thread_id;
    for (int i = 0; i < MAX_COUNT; i++) {
        // Lock the mutex before modifying the shared array
        pthread_mutex_lock(&mutex);

        // Perform a simple operation
        shared_array[i] += tid;

        // Print the current state of the array for demonstration purposes
        printf("Thread %ld incrementing index %d to %d\n", tid, i, shared_array[i]);

        // Unlock the mutex after modification
        pthread_mutex_unlock(&mutex);

        // Sleep to simulate some processing time
        usleep(1000); // sleep for 1 millisecond
    }
    pthread_exit(NULL);
}

// Function to initialize the shared array
void initialize_shared_array() {
    for (int i = 0; i < MAX_COUNT; i++) {
        shared_array[i] = 0; // Initialize all elements to zero
    }
}

// Function to print the final state of the shared array
void print_final_array() {
    printf("Final state of shared array:\n");
    for (int i = 0; i < MAX_COUNT; i++) {
        printf("Index %d: Value %d\n", i, shared_array[i]);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    long t;

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);
    
    // Initialize shared array
    initialize_shared_array();

    // Creating threads
    for (t = 0; t < NUM_THREADS; t++) {
        rc = pthread_create(&threads[t], NULL, thread_function, (void*)t);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread, %d\n", rc);
            exit(EXIT_FAILURE);
        }
    }

    // Joining threads to ensure they complete before moving on
    for (t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    // Print the final shared array
    print_final_array();

    // Destroy mutex
    pthread_mutex_destroy(&mutex);
    
    pthread_exit(NULL);
}