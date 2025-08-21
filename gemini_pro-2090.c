//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

// Define the number of elements in the array
#define ARRAY_SIZE 1000000

// Define the number of iterations for the performance test
#define ITERATIONS 1000

// Declare the global array
int64_t array[ARRAY_SIZE];

// Main function
int main(void) {
    // Initialize the array with random numbers
    srand(time(NULL));
    for (int64_t i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand();
    }

    // Start the performance test
    clock_t start = clock();
    for (int64_t j = 0; j < ITERATIONS; j++) {
        // Calculate the sum of the array elements
        int64_t sum = 0;
        for (int64_t i = 0; i < ARRAY_SIZE; i++) {
            sum += array[i];
        }

        // Calculate the average of the array elements
        double avg = (double)sum / ARRAY_SIZE;

        // Calculate the standard deviation of the array elements
        double stddev = 0;
        for (int64_t i = 0; i < ARRAY_SIZE; i++) {
            stddev += pow((array[i] - avg), 2);
        }
        stddev = sqrt(stddev / ARRAY_SIZE);

        // Print the results for each iteration
        printf("Iteration %" PRId64 ": Sum = %" PRId64 ", Avg = %.2f, StdDev = %.2f\n", j, sum, avg, stddev);
    }
    clock_t end = clock();

    // Calculate the total time taken for the performance test
    double total_time = (double)(end - start) / CLOCKS_PER_SEC;

    // Print the total time taken for the performance test
    printf("Total time taken: %.2f seconds\n", total_time);

    return 0;
}