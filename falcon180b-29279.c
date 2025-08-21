//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000
#define ITERATIONS 10

int main() {
    int i, j;
    double sum = 0.0;
    struct timespec start_time, end_time;
    double elapsed_time;

    // Initialize array
    int arr[SIZE];
    for (i = 0; i < SIZE; i++) {
        arr[i] = i;
    }

    // Warm up
    for (i = 0; i < ITERATIONS; i++) {
        for (j = 0; j < SIZE; j++) {
            sum += arr[j];
        }
    }

    // Start timer
    clock_gettime(CLOCK_REALTIME, &start_time);

    // Benchmark
    for (i = 0; i < ITERATIONS; i++) {
        for (j = 0; j < SIZE; j++) {
            sum += arr[j];
        }
    }

    // Stop timer
    clock_gettime(CLOCK_REALTIME, &end_time);

    // Calculate elapsed time
    elapsed_time = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_nsec - start_time.tv_nsec) / 1e9;

    // Print results
    printf("Array size: %d\n", SIZE);
    printf("Iterations: %d\n", ITERATIONS);
    printf("Elapsed time: %.9f seconds\n", elapsed_time);
    printf("Sum: %d\n", sum);

    return 0;
}