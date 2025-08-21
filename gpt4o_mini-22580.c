//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ITERATIONS 1000000

void benchmark_addition() {
    int a = 5, b = 7, result;
    clock_t start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result = a + b;
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Addition: Time taken for %d iterations: %f seconds\n", NUM_ITERATIONS, time_spent);
}

void benchmark_subtraction() {
    int a = 10, b = 3, result;
    clock_t start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result = a - b;
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Subtraction: Time taken for %d iterations: %f seconds\n", NUM_ITERATIONS, time_spent);
}

void benchmark_multiplication() {
    int a = 12, b = 8, result;
    clock_t start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result = a * b;
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Multiplication: Time taken for %d iterations: %f seconds\n", NUM_ITERATIONS, time_spent);
}

void benchmark_division() {
    double a = 9.0, b = 3.0, result;
    clock_t start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result = a / b;
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Division: Time taken for %d iterations: %f seconds\n", NUM_ITERATIONS, time_spent);
}

void benchmark_square_root() {
    double a = 144.0, result;
    clock_t start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result = sqrt(a);
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Square Root: Time taken for %d iterations: %f seconds\n", NUM_ITERATIONS, time_spent);
}

void benchmark_exponentiation() {
    double base = 2.0, exp = 10.0, result;
    clock_t start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        result = pow(base, exp);
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Exponentiation: Time taken for %d iterations: %f seconds\n", NUM_ITERATIONS, time_spent);
}

int main() {
    printf("Benchmarking various mathematical operations\n");
    
    benchmark_addition();
    benchmark_subtraction();
    benchmark_multiplication();
    benchmark_division();
    benchmark_square_root();
    benchmark_exponentiation();

    return 0;
}