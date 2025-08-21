//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_ELEMENTS 1000000 // Number of elements for the benchmarks
#define MAX_RANDOM 100 // Max random number for generation

double* generate_random_array(int size) {
    double* array = malloc(size * sizeof(double));
    if (!array) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < size; i++) {
        array[i] = (double)(rand() % MAX_RANDOM);
    }
    return array;
}

void free_memory(double* array) {
    free(array);
}

void benchmark_addition(double* a, double* b, double* result, int size) {
    clock_t start = clock();
    for (int i = 0; i < size; i++) {
        result[i] = a[i] + b[i];
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Addition Benchmark Time: %.6f seconds\n", time_spent);
}

void benchmark_multiplication(double* a, double* b, double* result, int size) {
    clock_t start = clock();
    for (int i = 0; i < size; i++) {
        result[i] = a[i] * b[i];
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Multiplication Benchmark Time: %.6f seconds\n", time_spent);
}

void benchmark_dot_product(double* a, double* b, int size) {
    clock_t start = clock();
    double dot_product = 0.0;
    for (int i = 0; i < size; i++) {
        dot_product += a[i] * b[i];
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Dot Product Benchmark Time: %.6f seconds, Result: %.2f\n", time_spent, dot_product);
}

void benchmark_matrix_multiplication(double* a, double* b, double* result, int n) {
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i * n + j] = 0.0; // Initialize result entry
            for (int k = 0; k < n; k++) {
                result[i * n + j] += a[i * n + k] * b[k * n + j];
            }
        }
    }
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Matrix Multiplication Benchmark Time: %.6f seconds\n", time_spent);
}

int main() {
    srand(time(NULL));

    // Benchmark array sizes
    int size = NUM_ELEMENTS;
    
    // Generate random arrays
    double* arrayA = generate_random_array(size);
    double* arrayB = generate_random_array(size);
    double* result = malloc(size * sizeof(double));
    
    if (!result) {
        fprintf(stderr, "Memory allocation failed!\n");
        free_memory(arrayA);
        free_memory(arrayB);
        exit(EXIT_FAILURE);
    }

    // Benchmark operations
    benchmark_addition(arrayA, arrayB, result, size);
    benchmark_multiplication(arrayA, arrayB, result, size);
    benchmark_dot_product(arrayA, arrayB, size);
    
    // For matrix multiplication, let's use a smaller size for practicality
    int n = 100; // 100x100 matrix
    double* matrixA = generate_random_array(n * n);
    double* matrixB = generate_random_array(n * n);
    double* matrixResult = malloc(n * n * sizeof(double));
    
    if (!matrixResult) {
        fprintf(stderr, "Memory allocation failed!\n");
        free_memory(arrayA);
        free_memory(arrayB);
        free_memory(result);
        free_memory(matrixA);
        free_memory(matrixB);
        exit(EXIT_FAILURE);
    }
    
    benchmark_matrix_multiplication(matrixA, matrixB, matrixResult, n);

    // Cleanup
    free_memory(arrayA);
    free_memory(arrayB);
    free_memory(result);
    free_memory(matrixA);
    free_memory(matrixB);
    free_memory(matrixResult);

    return 0;
}