//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define ARRAY_SIZE 1000000

int main(void) {
    int i;
    clock_t start, end;
    double time_taken;

    // Initialize the array with random numbers
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand();
    }

    // Start the clock
    start = clock();

    // Sort the array using the quicksort algorithm
    quicksort(array, 0, ARRAY_SIZE - 1);

    // Stop the clock
    end = clock();

    // Calculate the time taken to sort the array
    time_taken = ((double) (end - start)) / CLOCKS_PER_SEC;

    // Print the time taken to sort the array
    printf("Time taken to sort the array: %f seconds\n", time_taken);

    // Free the memory allocated for the array
    free(array);

    return 0;
}

void quicksort(int *array, int low, int high) {
    int pivot, i, j;

    if (low < high) {
        // Select the pivot element
        pivot = array[high];

        // Partition the array
        i = low - 1;
        for (j = low; j < high; j++) {
            if (array[j] <= pivot) {
                i++;

                // Swap the elements
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }

        // Swap the pivot element
        int temp = array[i + 1];
        array[i + 1] = array[high];
        array[high] = temp;

        // Recursively sort the two subarrays
        quicksort(array, low, i);
        quicksort(array, i + 2, high);
    }
}