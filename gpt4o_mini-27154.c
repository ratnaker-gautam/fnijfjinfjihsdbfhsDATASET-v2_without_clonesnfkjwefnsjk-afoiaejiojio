//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

// Function to fill an array with random numbers
void fill_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Fill with random numbers between 0 and 99
    }
}

// Function to perform a benchmark on sorting algorithms
void benchmark_sort(void (*sort_function)(int*, int), int *array, int size, const char *sort_name) {
    // Create a copy of the array to avoid modifying the original
    int *temp_array = malloc(size * sizeof(int));
    if (!temp_array) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < size; i++) {
        temp_array[i] = array[i];
    }

    // Start the clock
    clock_t start = clock();
    
    // Call the sorting function
    sort_function(temp_array, size);
    
    // Stop the clock
    clock_t end = clock();
    
    // Calculate and print the time taken
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken by %s: %f seconds\n", sort_name, time_taken);
    
    free(temp_array);
}

// Simple Bubble Sort Implementation
void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Simple Insertion Sort Implementation
void insertion_sort(int *array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

// Simple Selection Sort Implementation
void selection_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[min_index]) {
                min_index = j;
            }
        }
        int temp = array[i];
        array[i] = array[min_index];
        array[min_index] = temp;
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }
    
    // Fill the array with random numbers
    fill_array(array, ARRAY_SIZE);
    
    // Benchmark Bubble Sort
    benchmark_sort(bubble_sort, array, ARRAY_SIZE, "Bubble Sort");
    
    // Fill the array again for the next benchmark
    fill_array(array, ARRAY_SIZE);
    
    // Benchmark Insertion Sort
    benchmark_sort(insertion_sort, array, ARRAY_SIZE, "Insertion Sort");
    
    // Fill the array again for the next benchmark
    fill_array(array, ARRAY_SIZE);
    
    // Benchmark Selection Sort
    benchmark_sort(selection_sort, array, ARRAY_SIZE, "Selection Sort");
    
    free(array); // Clean up memory
    return EXIT_SUCCESS;
}