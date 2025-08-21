//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: automated
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of elements in the array
#define ARRAY_SIZE 1000000

// Create an array of integers
int32_t array[ARRAY_SIZE];

// Function to initialize the array with random values
void initialize_array() {
    for (int32_t i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000000;
    }
}

// Function to sort the array using the quicksort algorithm
void quicksort(int32_t *array, int32_t low, int32_t high) {
    if (low < high) {
        // Choose a pivot element
        int32_t pivot = array[(low + high) / 2];

        // Partition the array into two subarrays
        int32_t i = low - 1;
        int32_t j = high + 1;
        while (1) {
            while (array[++i] < pivot);
            while (array[--j] > pivot);
            if (i >= j) {
                break;
            }
            // Swap the elements at indices i and j
            int32_t temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }

        // Recursively sort the two subarrays
        quicksort(array, low, j);
        quicksort(array, j + 1, high);
    }
}

// Function to print the array
void print_array() {
    for (int32_t i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    // Initialize the array with random values
    initialize_array();

    // Sort the array using the quicksort algorithm
    quicksort(array, 0, ARRAY_SIZE - 1);

    // Print the sorted array
    print_array();

    return 0;
}