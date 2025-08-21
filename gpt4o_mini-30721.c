//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int inputArray[ARRAY_SIZE];
int outputArray[ARRAY_SIZE];

// Function to calculate the square of numbers in the array
void* square(void* arg) {
    int thread_id = *(int*)arg;
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    int start_index = thread_id * chunk_size;
    int end_index = (thread_id + 1) * chunk_size;

    for (int i = start_index; i < end_index; i++) {
        outputArray[i] = inputArray[i] * inputArray[i];
    }
    return NULL;
}

// Function to initialize the input array with random numbers
void initializeArray() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        inputArray[i] = rand() % 100;
    }
}

// Function to print a portion of the output array (for verification)
void printResults(int start, int end) {
    for (int i = start; i < end; i++) {
        printf("inputArray[%d]: %d, outputArray[%d]: %d\n", i, inputArray[i], i, outputArray[i]);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize the input array
    initializeArray();

    // Create threads to perform the computation
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, square, (void*)&thread_ids[i]) != 0) {
            perror("Error creating thread");
            exit(1);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print a portion of the results for verification
    printResults(0, 10); // Print first 10 results
    printf("...\n");
    printResults(ARRAY_SIZE - 10, ARRAY_SIZE); // Print last 10 results

    return 0;
}