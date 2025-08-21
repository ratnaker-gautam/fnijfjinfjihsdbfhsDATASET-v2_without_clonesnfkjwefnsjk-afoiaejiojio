//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 1000000

int main() {
    int *arr;
    int i;
    clock_t start, end;
    double cpu_time_used;

    // Allocate memory for array
    arr = (int *) malloc(NUM_ELEMENTS * sizeof(int));
    if (!arr) {
        printf("Memory error\n");
        exit(1);
    }

    // Initialize array with random values
    for (i = 0; i < NUM_ELEMENTS; i++) {
        arr[i] = rand() % 100;
    }

    // Start timer
    start = clock();

    // Sort array using quicksort algorithm
    quicksort(arr, 0, NUM_ELEMENTS - 1);

    // Stop timer
    end = clock();

    // Calculate CPU time used
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Sorted array:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Time taken: %lf seconds\n", cpu_time_used);

    free(arr);
    return 0;
}

// Quicksort algorithm
void quicksort(int arr[], int low, int high) {
    int i, j, pivot, temp;
    if (low < high) {
        pivot = partition(arr, low, high);
        quicksort(arr, low, pivot - 1);
        quicksort(arr, pivot + 1, high);
    }
}

// Partition function for quicksort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}