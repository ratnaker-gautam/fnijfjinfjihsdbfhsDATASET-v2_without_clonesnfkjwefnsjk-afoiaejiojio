//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ELEMENTS 10000

// Global data shared by all threads
int data[NUM_ELEMENTS];
int results[NUM_ELEMENTS];

// Function to be executed by each thread
void *sum_thread(void *arg) {
    int start = *(int *) arg;
    int end = start + NUM_ELEMENTS / NUM_THREADS;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += data[i];
    }

    results[start / NUM_ELEMENTS] = sum;

    return NULL;
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Fill data array with random numbers
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        data[i] = rand() % 100;
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i] = i * NUM_ELEMENTS / NUM_THREADS;
        pthread_create(&threads[i], NULL, sum_thread, &thread_args[i]);
    }

    // Join threads and print results
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Sum of elements in data array: %d\n", results[0]);

    return 0;
}