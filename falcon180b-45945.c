//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int main() {
    int i;
    int *array;
    clock_t start, end;

    // Allocate memory for the array
    array = (int *)malloc(SIZE * sizeof(int));

    // Initialize the array with random values
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort
    start = clock();
    quicksort(array, 0, SIZE - 1);
    end = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Print the execution time
    printf("Execution time: %ld ms\n", end - start);

    // Free the memory allocated for the array
    free(array);

    return 0;
}

// Quicksort algorithm
void quicksort(int *array, int left, int right) {
    int i, j;
    int pivot;

    if (left < right) {
        pivot = partition(array, left, right);

        // Recursively sort elements before and after the pivot
        quicksort(array, left, pivot - 1);
        quicksort(array, pivot + 1, right);
    }
}

// Partition function for quicksort
int partition(int *array, int left, int right) {
    int pivot = array[right];
    int i = left;

    for (int j = left; j < right; j++) {
        if (array[j] <= pivot) {
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
        }
    }

    // Swap the pivot element with the element at its correct position
    int temp = array[i];
    array[i] = array[right];
    array[right] = temp;

    return i;
}