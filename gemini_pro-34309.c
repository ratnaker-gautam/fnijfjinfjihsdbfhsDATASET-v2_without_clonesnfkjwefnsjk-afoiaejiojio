//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A simple function to measure the execution time of a code block
double measure_time(void (*code_block)()) {
    clock_t start = clock();
    code_block();
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

// A function to perform a simple calculation
void calculation() {
    int i, j, k;
    for (i = 0; i < 1000000; i++) {
        for (j = 0; j < 1000; j++) {
            k = i * j;
        }
    }
}

// A function to perform a more complex calculation
void complex_calculation() {
    int i, j, k;
    for (i = 0; i < 1000000; i++) {
        for (j = 0; j < 1000; j++) {
            k = i * j + j * j;
        }
    }
}

// A function to perform a memory-intensive operation
void memory_intensive_operation() {
    int *array = malloc(1000000 * sizeof(int));
    for (int i = 0; i < 1000000; i++) {
        array[i] = i;
    }
    free(array);
}

int main() {
    // Measure the execution time of the simple calculation
    double time_simple = measure_time(calculation);

    // Measure the execution time of the complex calculation
    double time_complex = measure_time(complex_calculation);

    // Measure the execution time of the memory-intensive operation
    double time_memory = measure_time(memory_intensive_operation);

    // Print the results
    printf("Simple calculation: %.6f seconds\n", time_simple);
    printf("Complex calculation: %.6f seconds\n", time_complex);
    printf("Memory-intensive operation: %.6f seconds\n", time_memory);

    return 0;
}