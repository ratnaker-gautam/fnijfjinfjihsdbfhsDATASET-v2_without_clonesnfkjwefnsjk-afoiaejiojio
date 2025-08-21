//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void perform_array_sort(int *array, int size);
void benchmark_sort(int *array, int size);
void generate_random_array(int *array, int size);
void print_array(int *array, int size);

#define ARRAY_SIZE 10000

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Allocate memory for the array
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    // Generate a random array
    generate_random_array(array, ARRAY_SIZE);
    printf("Generated array:\n");
    print_array(array, 10); // Print first 10 elements for brevity

    // Perform benchmarking on the sorting function
    benchmark_sort(array, ARRAY_SIZE);

    // Clean up allocated memory
    free(array);
    return EXIT_SUCCESS;
}

// Function to generate a random array of integers
void generate_random_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

// Function to print the contents of the array
void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Function to perform a basic bubble sort
void perform_array_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap the elements
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Function to benchmark the sorting algorithm
void benchmark_sort(int *array, int size) {
    clock_t start, end;
    double cpu_time_used;

    // Duplicate the array for fair benchmarking
    int *array_copy = (int *)malloc(size * sizeof(int));
    if (array_copy == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < size; i++) {
        array_copy[i] = array[i];
    }

    // Start timing the sorting function
    start = clock();
    
    perform_array_sort(array_copy, size);
    
    // End timing
    end = clock();
    
    // Calculate the time taken
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    // Output results
    printf("Sorting completed in %f seconds.\n", cpu_time_used);
    
    // Clean up copied array memory
    free(array_copy);
}