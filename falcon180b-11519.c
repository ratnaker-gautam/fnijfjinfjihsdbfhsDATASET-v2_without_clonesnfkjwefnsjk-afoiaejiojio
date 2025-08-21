//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TRIALS 1000000
#define ARRAY_SIZE 1000000

int main() {
    int i, j;
    int *array;
    clock_t start, end;

    // Allocate memory for the array
    array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        printf("Error: Failed to allocate memory for the array.\n");
        return 1;
    }

    // Initialize the array with random values
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort
    start = clock();
    for (i = 0; i < NUM_TRIALS; i++) {
        quicksort(array, 0, ARRAY_SIZE - 1);
    }
    end = clock();

    // Calculate the average time taken for sorting
    double avg_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Average time taken for sorting: %.6f seconds\n", avg_time);

    // Free the memory allocated for the array
    free(array);

    return 0;
}

// Quicksort function
void quicksort(int arr[], int left, int right) {
    int i = left, j = right;
    int tmp;
    int pivot = arr[(left + right) / 2];

    /* partition */
    while (i <= j) {
        while (arr[i] > pivot)
            i++;
        while (arr[j] < pivot)
            j--;
        if (i <= j) {
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    /* recursion */
    if (left < j)
        quicksort(arr, left, j);
    if (i < right)
        quicksort(arr, i, right);
}