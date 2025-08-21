//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 1000000

int main() {
    int *array;
    int i, j;
    clock_t start, end;

    // Allocate memory for the array
    array = (int *)malloc(NUM_ELEMENTS * sizeof(int));

    if (array == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Initialize the array
    for (i = 0; i < NUM_ELEMENTS; i++) {
        array[i] = i;
    }

    // Measure the time taken to sort the array
    start = clock();
    for (i = 0; i < NUM_ELEMENTS - 1; i++) {
        for (j = 0; j < NUM_ELEMENTS - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    end = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Calculate the time taken to sort the array
    double elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken to sort the array: %.6f seconds\n", elapsed_time);

    // Free the memory allocated for the array
    free(array);

    return 0;
}