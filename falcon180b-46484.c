//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 1000000
#define MAX_VALUE 1000000

int main() {
    int *arr;
    int i;
    clock_t start, end;
    double cpu_time_used;

    // Allocate memory for the array
    arr = (int *)malloc(NUM_ELEMENTS * sizeof(int));
    if (arr == NULL) {
        printf("Memory error\n");
        return 1;
    }

    // Initialize the array with random values
    for (i = 0; i < NUM_ELEMENTS; i++) {
        arr[i] = rand() % MAX_VALUE;
    }

    // Sort the array using quicksort
    start = clock();
    quicksort(arr, 0, NUM_ELEMENTS - 1);
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Quicksort time: %.3f seconds\n", cpu_time_used);

    // Free the memory allocated for the array
    free(arr);

    return 0;
}

void quicksort(int arr[], int low, int high) {
    int i = low, j = high;
    int tmp;
    int pivot = arr[(low + high) / 2];

    /* partition */
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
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
    if (low < j)
        quicksort(arr, low, j);
    if (i < high)
        quicksort(arr, i, high);
}