//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ARRAY_SIZE 10000

// Function prototypes
void initialize_array(int *array, size_t size);
void benchmark_sort(int *array, size_t size, int iterations);
void bubble_sort(int *array, size_t size);
bool is_sorted(int *array, size_t size);
void swap(int *x, int *y);

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    // Initialize the array with random values
    initialize_array(array, ARRAY_SIZE);
    
    // Benchmarking bubble sort with a paranoid level of scrutiny
    int iterations = 5; // Number of iterations for averaging
    printf("Starting benchmark for bubble sort...\n");
    benchmark_sort(array, ARRAY_SIZE, iterations);
    
    free(array);
    return EXIT_SUCCESS;
}

// Function to initialize an array with random integers
void initialize_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 10000; // Random numbers between 0-9999
    }
}

// Function to benchmark the sorting process
void benchmark_sort(int *array, size_t size, int iterations) {
    clock_t start, end;
    double total_time = 0.0;

    for (int i = 0; i < iterations; i++) {
        // Create a copy of the array for each sort to ensure fairness
        int *array_copy = (int *)malloc(size * sizeof(int));
        if (array_copy == NULL) {
            fprintf(stderr, "Memory allocation failed during benchmark!\n");
            exit(EXIT_FAILURE);
        }
        for (size_t j = 0; j < size; j++) {
            array_copy[j] = array[j];
        }

        // Start the timer
        start = clock();
        bubble_sort(array_copy, size);
        end = clock();

        // Check if the array is sorted
        if (!is_sorted(array_copy, size)) {
            fprintf(stderr, "Sorting failed for iteration %d!\n", i);
            free(array_copy);
            exit(EXIT_FAILURE);
        }

        // Calculate time taken for this iteration
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        total_time += time_taken;
        printf("Iteration %d: Time taken = %.6f seconds\n", i + 1, time_taken);
        
        free(array_copy);
    }

    double average_time = total_time / iterations;
    printf("Average time taken for bubble sort: %.6f seconds\n", average_time);
}

// Function to perform bubble sort
void bubble_sort(int *array, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        bool swapped = false;
        for (size_t j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break; // No swaps means the array is sorted
        }
    }
}

// Function to check if the array is sorted
bool is_sorted(int *array, size_t size) {
    for (size_t i = 1; i < size; i++) {
        if (array[i] < array[i - 1]) {
            return false; // Array is not sorted
        }
    }
    return true; // Array is sorted
}

// Function to swap two integers
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}