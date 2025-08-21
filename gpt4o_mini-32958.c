//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ITERATIONS 100000000

void benchmark_operations() {
    double sum = 0.0;
    double diff = 0.0;
    double prod = 1.0;
    double quot = 1.0;

    clock_t start, end;
    double cpu_time_used;

    // Benchmarking addition
    start = clock();
    for (long i = 0; i < NUM_ITERATIONS; i++) {
        sum += (double)i + 1.0;
    }
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Addition time: %f seconds\n", cpu_time_used);

    // Benchmarking subtraction
    start = clock();
    for (long i = 0; i < NUM_ITERATIONS; i++) {
        diff -= (double)i + 1.0;
    }
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Subtraction time: %f seconds\n", cpu_time_used);

    // Benchmarking multiplication
    start = clock();
    for (long i = 1; i <= NUM_ITERATIONS; i++) {
        prod *= (double)i * 1.01;
    }
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Multiplication time: %f seconds\n", cpu_time_used);

    // Reset prod for a meaningful test
    prod = 1.0;

    // Benchmarking division
    start = clock();
    for (long i = 1; i <= NUM_ITERATIONS; i++) {
        quot /= (double)i + 1.0;
    }
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Division time: %f seconds\n", cpu_time_used);
}

int main() {
    printf("Benchmarking arithmetic operations over %ld iterations:\n", NUM_ITERATIONS);
    benchmark_operations();
    return 0;
}