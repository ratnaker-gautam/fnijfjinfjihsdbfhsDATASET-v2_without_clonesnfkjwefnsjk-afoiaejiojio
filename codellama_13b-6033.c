//Code Llama-13B DATASET v1.0 Category: Benchmarking ; Style: asynchronous
/*
 * C Benchmarking Example Program
 *
 * This program demonstrates how to write an asynchronous C program
 * that benchmarks the performance of a function.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ITERATIONS 1000000

void function_to_benchmark(int *array, int size) {
    // Your function to benchmark goes here
    int i;
    for (i = 0; i < size; i++) {
        array[i] = array[i] * 2;
    }
}

int main() {
    int i;
    int size = 100000;
    int *array = malloc(size * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

    // Initialize the array with random values
    for (i = 0; i < size; i++) {
        array[i] = rand();
    }

    // Benchmark the function
    clock_t start = clock();
    function_to_benchmark(array, size);
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Print the result
    printf("Time taken: %f seconds\n", time_taken);

    // Free the memory
    free(array);

    return 0;
}