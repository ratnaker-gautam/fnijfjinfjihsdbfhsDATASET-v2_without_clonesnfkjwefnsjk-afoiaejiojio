//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 1000000
#define MIN_VALUE 1
#define MAX_VALUE 1000000

int main() {
    int *array = (int*) malloc(NUM_ELEMENTS * sizeof(int));
    int i;

    // Fill array with random values
    srand(time(NULL));
    for (i = 0; i < NUM_ELEMENTS; i++) {
        array[i] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
    }

    // Sort the array using quicksort
    quicksort(array, 0, NUM_ELEMENTS - 1);

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Free memory
    free(array);
    return 0;
}

// Quicksort algorithm implementation
void quicksort(int *array, int left, int right) {
    int i = left, j = right;
    int pivot = array[(left + right) / 2];

    // Partition the array
    while (i <= j) {
        while (array[i] < pivot) {
            i++;
        }
        while (array[j] > pivot) {
            j--;
        }
        if (i <= j) {
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
            j--;
        }
    }

    // Recursively sort left and right partitions
    if (left < j) {
        quicksort(array, left, j);
    }
    if (i < right) {
        quicksort(array, i, right);
    }
}