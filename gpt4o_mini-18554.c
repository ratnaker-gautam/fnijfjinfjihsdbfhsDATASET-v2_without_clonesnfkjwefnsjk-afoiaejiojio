//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 10000

// Function to populate an array with random integers
void populate_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 10000; // Random integers between 0 and 9999
    }
}

// Function to perform a simple bubble sort on an array
void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap the numbers if they are in the wrong order
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Function to perform a simple selection sort on an array
void selection_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[min_idx]) {
                min_idx = j;
            }
        }
        // Swap the found minimum element with the first element
        int temp = array[min_idx];
        array[min_idx] = array[i];
        array[i] = temp;
    }
}

// Function to check if the array is sorted
int is_sorted(int *array, int size) {
    for (int i = 1; i < size; i++) {
        if (array[i] < array[i - 1]) {
            return 0; // Not sorted
        }
    }
    return 1; // Sorted
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Arrays for storing values
    int array1[MAX_SIZE];
    int array2[MAX_SIZE];

    // Size of array for sorting
    int size = 1000; // Modify size to test different cases

    // Populate the arrays with random values
    populate_array(array1, size);
    memcpy(array2, array1, size * sizeof(int)); // Copy for second sorting method

    // Time the bubble sort function
    clock_t start_time = clock();
    bubble_sort(array1, size);
    clock_t end_time = clock();
    double bubble_sort_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    // Check if sorted
    if (is_sorted(array1, size)) {
        printf("Bubble Sort completed successfully in %.6f seconds.\n", bubble_sort_time);
    } else {
        printf("Bubble Sort failed to sort the array.\n");
    }

    // Time the selection sort function
    start_time = clock();
    selection_sort(array2, size);
    end_time = clock();
    double selection_sort_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    // Check if sorted
    if (is_sorted(array2, size)) {
        printf("Selection Sort completed successfully in %.6f seconds.\n", selection_sort_time);
    } else {
        printf("Selection Sort failed to sort the array.\n");
    }

    // Compare sorting times
    printf("\nComparison of sorting algorithms:\n");
    printf("Bubble Sort Time: %.6f seconds\n", bubble_sort_time);
    printf("Selection Sort Time: %.6f seconds\n", selection_sort_time);

    if (bubble_sort_time < selection_sort_time) {
        printf("Bubble Sort is faster than Selection Sort.\n");
    } else {
        printf("Selection Sort is faster than or equal to Bubble Sort.\n");
    }

    return 0;
}