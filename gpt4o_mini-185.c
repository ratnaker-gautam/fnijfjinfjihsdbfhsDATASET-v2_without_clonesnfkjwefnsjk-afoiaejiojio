//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_ITERATIONS 1000000

void benchmark_addition() {
    volatile double result = 0.0; // Use volatile to prevent optimization
    clock_t start, end;

    start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result += 1.0 + 2.0; // Simple addition
    }
    end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Addition Benchmark: Time taken: %f seconds, Result: %f\n", time_taken, result);
}

void benchmark_multiplication() {
    volatile double result = 0.0;
    clock_t start, end;

    start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result += 1.0 * 2.0; // Simple multiplication
    }
    end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Multiplication Benchmark: Time taken: %f seconds, Result: %f\n", time_taken, result);
}

void benchmark_sqrt() {
    volatile double result = 0.0;
    clock_t start, end;

    start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result += sqrt(12345.6789); // Square root calculation
    }
    end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Square Root Benchmark: Time taken: %f seconds, Result: %f\n", time_taken, result);
}

void benchmark_exponential() {
    volatile double result = 0.0;
    clock_t start, end;

    start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result += exp(1.0); // Exponential calculation
    }
    end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Exponential Benchmark: Time taken: %f seconds, Result: %f\n", time_taken, result);
}

void benchmark_logarithm() {
    volatile double result = 0.0;
    clock_t start, end;

    start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result += log(10.0); // Logarithm calculation
    }
    end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Logarithm Benchmark: Time taken: %f seconds, Result: %f\n", time_taken, result);
}

int main() {
    printf("Benchmarking Basic Mathematical Operations:\n");

    benchmark_addition();
    benchmark_multiplication();
    benchmark_sqrt();
    benchmark_exponential();
    benchmark_logarithm();

    return 0;
}