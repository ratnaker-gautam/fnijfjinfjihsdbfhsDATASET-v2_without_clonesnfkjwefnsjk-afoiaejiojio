//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

// Define constants for performance
#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

// Structure to hold thread data
typedef struct {
    int *array;
    long startIndex;
    long endIndex;
} ThreadData;

// Global array for manipulation
int array[ARRAY_SIZE];

// Function used for processing array parts
void *processArray(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    long sum = 0;

    for (long i = data->startIndex; i < data->endIndex; ++i) {
        // Performance-critical operation: simple sum of elements
        sum += data->array[i];
    }

    // Write the sum to a safe file
    FILE *resultFile = fopen("result.txt", "a");
    fprintf(resultFile, "Thread sum from index %ld to %ld: %ld\n", data->startIndex, data->endIndex, sum);
    fclose(resultFile);

    return NULL;
}

// Main function orchestrating the multithreaded operations
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the global array with random integers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];
    long chunkSize = ARRAY_SIZE / NUM_THREADS;

    // Create threads to process the array
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].array = array;
        threadData[i].startIndex = i * chunkSize;
        threadData[i].endIndex = (i + 1) * chunkSize;

        // Handle the last thread's end index for remaining items
        if (i == NUM_THREADS - 1) {
            threadData[i].endIndex = ARRAY_SIZE;            
        }

        // Start the thread
        pthread_create(&threads[i], NULL, processArray, (void *)&threadData[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Output completion message
    printf("Array processing complete. Results have been written to 'result.txt'.\n");

    return 0;
}