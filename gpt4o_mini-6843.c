//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000 // Define maximum size for data arrays
#define MIN_SIZE 10 // Define minimum size for data arrays
#define STEP_SIZE 10000 // Define step size for increasing array size
#define NUM_TRIALS 10 // Number of trials for averaging

// Function to generate an array of random integers
void generate_random_array(int* array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 100; // Generate random numbers between 0 and 99
    }
}

// Function to perform bubble sort on an array
void bubble_sort(int* array, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        for (size_t j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap elements
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Function to benchmark sorting algorithm
double benchmark_sort(void (*sort_func)(int*, size_t), int* array, size_t size) {
    clock_t start_time = clock(); // Start time
    sort_func(array, size); // Call sorting function
    clock_t end_time = clock(); // End time
    return (double)(end_time - start_time) / CLOCKS_PER_SEC; // Calculate time taken
}

// Main program
int main() {
    srand(time(0)); // Seed for random number generation
    
    printf("Benchmarking Bubble Sort Algorithm\n");
    printf("===================================\n");
    printf("Array Size\tAverage Time (s)\n");
    printf("===================================\n");
    
    for (size_t size = MIN_SIZE; size <= MAX_SIZE; size += STEP_SIZE) {
        double total_time = 0.0;

        for (int trial = 0; trial < NUM_TRIALS; trial++) {
            int* array = (int*)malloc(size * sizeof(int)); // Dynamically allocate memory for array
            if (array == NULL) {
                fprintf(stderr, "Memory allocation failed!\n");
                return 1; // Exit with error
            }
            
            generate_random_array(array, size); // Generate random array
            total_time += benchmark_sort(bubble_sort, array, size); // Benchmark sorting
            
            free(array); // Free allocated memory
        }
        
        double average_time = total_time / NUM_TRIALS; // Calculate average time
        printf("%-10zu\t%.6f\n", size, average_time); // Print results
    }
    
    printf("===================================\n");
    printf("Benchmarking complete.\n");

    return 0; // Successful exit
}