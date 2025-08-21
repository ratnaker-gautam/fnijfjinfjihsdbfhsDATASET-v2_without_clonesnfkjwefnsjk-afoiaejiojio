//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate an array of random numbers
void generate_random_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 1000;  // Random numbers between 0 and 999
    }
}

// Function to sort the array using Bubble Sort
void bubble_sort(int *array, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        for (size_t j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Function to sort the array using Quick Sort
void quick_sort(int *array, int low, int high) {
    if (low < high) {
        int pivot = array[high];
        int i = (low - 1);
        
        for (int j = low; j <= high - 1; j++) {
            if (array[j] < pivot) {
                i++;
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
        int temp = array[i + 1];
        array[i + 1] = array[high];
        array[high] = temp;
        
        int partition_index = i + 1;
        quick_sort(array, low, partition_index - 1);
        quick_sort(array, partition_index + 1, high);
    }
}

// Function to be used for benchmarking
void benchmark_sort(void (*sort_function)(int*, size_t), int *array, size_t size) {
    clock_t start = clock();
    sort_function(array, size);
    clock_t end = clock();
    
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", time_taken);
}

// Function to create a duplicate of the array for sorting
int* duplicate_array(int *array, size_t size) {
    int *copy = malloc(size * sizeof(int));
    if (copy == NULL) {
        perror("Failed to allocate memory for array copy");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < size; i++) {
        copy[i] = array[i];
    }
    return copy;
}

// Main function
int main() {
    srand(time(NULL));  // Seed the random number generator

    size_t size = 1000;  // Size of the random array
    int *random_array = malloc(size * sizeof(int));
    
    if (random_array == NULL) {
        perror("Failed to allocate memory for random array");
        return EXIT_FAILURE;
    }
    
    generate_random_array(random_array, size);
    
    printf("Benchmarking Bubble Sort\n");
    int *array_to_sort = duplicate_array(random_array, size);
    benchmark_sort(bubble_sort, array_to_sort, size);
    free(array_to_sort);
    
    printf("Benchmarking Quick Sort\n");
    array_to_sort = duplicate_array(random_array, size);
    benchmark_sort(quick_sort, array_to_sort, size);
    free(array_to_sort);
    
    free(random_array);
    return EXIT_SUCCESS;
}