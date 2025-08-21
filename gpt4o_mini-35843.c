//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 1000000

void fill_array(float *array, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        array[i] = (float)(rand() % 10000) / 100.0f; // Fill with random float values
    }
}

void benchmark_sort(float *array, size_t size) {
    // Simple Bubble Sort for demonstration purposes
    for (size_t i = 0; i < size - 1; ++i) {
        for (size_t j = 0; j < size - i - 1; ++j) {
            if (array[j] > array[j + 1]) {
                float temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

double benchmark_function(void (*func)(float*, size_t), float *array, size_t size) {
    clock_t start_time = clock();
    func(array, size);
    clock_t end_time = clock();
    return (double)(end_time - start_time) / CLOCKS_PER_SEC;
}

void benchmark_math_operations(size_t iterations) {
    double sum = 0.0;
    for(size_t i = 0; i < iterations; i++) {
        sum += sin(i) + cos(i) + tan(i); // Random math operations
    }
    printf("Math operation result: %f\n", sum);
}

int main() {
    srand((unsigned int)time(NULL)); // Seed for random number generation

    // Allocate memory for array
    float *array = (float *)malloc(ARRAY_SIZE * sizeof(float));
    if (!array) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    // Fill the array
    fill_array(array, ARRAY_SIZE);

    // Benchmark the sorting function
    double sort_time = benchmark_function(benchmark_sort, array, ARRAY_SIZE);
    printf("Sorting time: %f seconds\n", sort_time);

    // Benchmarking simple math operations
    double math_time = 0.0;
    for (size_t i = 0; i < 5; ++i) { // Run multiple iterations to average time
        clock_t start_time = clock();
        benchmark_math_operations(1000000);
        clock_t end_time = clock();
        math_time += (double)(end_time - start_time) / CLOCKS_PER_SEC;
    }
    
    printf("Average time for math operations: %f seconds\n", math_time / 5);

    // Clean up
    free(array);
    return EXIT_SUCCESS;
}