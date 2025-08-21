//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

void initialize_array(int *array, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        array[i] = rand() % 100; // Initialize with random numbers between 0 and 99
    }
}

void sort_array(int *array, size_t size) {
    // A simple implementation of bubble sort for demonstration purposes
    for (size_t i = 0; i < size - 1; ++i) {
        for (size_t j = 0; j < size - 1 - i; ++j) {
            if (array[j] > array[j + 1]) {
                // Swap
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void benchmark_sort_function() {
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    initialize_array(array, ARRAY_SIZE);
    
    clock_t start_time = clock();
    sort_array(array, ARRAY_SIZE);
    clock_t end_time = clock();
    
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Sorting %zu elements took %f seconds.\n", ARRAY_SIZE, time_taken);

    free(array);
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    printf("Benchmarking sorting function...\n");
    
    for (int i = 0; i < 5; ++i) {
        printf("Run %d:\n", i + 1);
        benchmark_sort_function();
    }
    
    return 0;
}