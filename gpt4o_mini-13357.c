//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

// Structure to hold thread data
typedef struct {
    float *array;
    long startIdx;
    long endIdx;
    float result;
} ThreadData;

// Function to perform complex calculations
void* threadFunction(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    float sum = 0.0;

    for (long i = data->startIdx; i < data->endIdx; i++) {
        // Perform some complex operation, for simplicity we just compute the square
        sum += data->array[i] * data->array[i];
    }

    data->result = sum;
    return NULL;
}

// Function to initialize array with random floating point numbers
void initializeArray(float *array, long size) {
    srand(time(NULL)); // Seed the random number generator
    for (long i = 0; i < size; i++) {
        array[i] = (float)(rand() % 1000) / 10.0; // Generates numbers between 0.0 and 99.9
    }
}

// Function to sum the results from all threads
float sumResults(ThreadData *threadData) {
    float totalSum = 0.0;
    for (int i = 0; i < NUM_THREADS; i++) {
        totalSum += threadData[i].result;
    }
    return totalSum;
}

int main() {
    float *array = malloc(sizeof(float) * ARRAY_SIZE);
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    initializeArray(array, ARRAY_SIZE);

    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];

    long segmentSize = ARRAY_SIZE / NUM_THREADS;

    // Create threads to perform calculations
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].array = array;
        threadData[i].startIdx = i * segmentSize;
        threadData[i].endIdx = (i + 1) * segmentSize;
        threadData[i].result = 0.0;

        if (i == NUM_THREADS - 1) {
            // Make sure the last thread processes any remaining elements
            threadData[i].endIdx = ARRAY_SIZE;
        }

        // Create the thread to run the computation
        if (pthread_create(&threads[i], NULL, threadFunction, &threadData[i]) != 0) {
            fprintf(stderr, "Failed to create thread %d\n", i);
            free(array);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Sum the results from each thread
    float totalSum = sumResults(threadData);

    // Output the result
    printf("Total Sum of Squares: %f\n", totalSum);

    // Clean up
    free(array);

    return EXIT_SUCCESS;
}