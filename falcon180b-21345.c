//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int *arr;
    int i, j;
    clock_t start, end;

    // Allocate memory for array
    arr = (int *)malloc(MAX_SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Memory error\n");
        exit(1);
    }

    // Initialize array with random values
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using quicksort algorithm
    start = clock();
    quicksort(arr, 0, MAX_SIZE - 1);
    end = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Measure and print the execution time
    printf("Execution time: %.6f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Free allocated memory
    free(arr);

    return 0;
}

// Quicksort algorithm implementation
void quicksort(int *arr, int left, int right) {
    int i = left, j = right;
    int pivot = arr[(left + right) / 2];

    // Partition
    while (i <= j) {
        while (arr[i] > pivot)
            i++;
        while (arr[j] < pivot)
            j--;
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    // Recursion
    if (left < j)
        quicksort(arr, left, j);
    if (i < right)
        quicksort(arr, i, right);
}