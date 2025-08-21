//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 10000
#define ITERATIONS 100

// Function to perform a simple mathematical operation
void performCalculation(double *array) {
    for (int i = 0; i < SIZE; i++) {
        array[i] = sin(array[i]) + cos(array[i]);
    }
}

// Function to allocate memory for the array
double* allocateArray() {
    double *array = (double*) malloc(SIZE * sizeof(double));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    // Initialize the array with some values
    for (int i = 0; i < SIZE; i++) {
        array[i] = (double) i / 10.0;
    }
    return array;
}

// Function to free allocated memory
void freeArray(double *array) {
    free(array);
}

// Benchmarking function to measure the time taken by calculations
void benchmark() {
    // Create and initialize the array
    double *array = allocateArray();

    // Measurement variables
    clock_t start, end;
    double cpu_time_used;

    // Run the function multiple times and calculate average time
    double total_time = 0.0;
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {
        start = clock();
        performCalculation(array);
        end = clock();

        cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
        total_time += cpu_time_used;
        printf("Iteration %d: Time taken = %f seconds\n", iteration + 1, cpu_time_used);
    }

    double average_time = total_time / ITERATIONS;
    printf("\nAverage time taken for %d iterations = %f seconds\n", ITERATIONS, average_time);

    // Free the allocated memory
    freeArray(array);
}

int main() {
    printf("Benchmarking Simple Mathematical Calculations!\n");
    benchmark();
    return 0;
}