//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int main(int argc, char *argv[]) {
    int i, j;
    int *arr1, *arr2;
    clock_t start, end;

    // Allocate memory for arrays
    arr1 = (int *)malloc(SIZE * sizeof(int));
    arr2 = (int *)malloc(SIZE * sizeof(int));

    // Initialize arrays with random values
    for (i = 0; i < SIZE; i++) {
        arr1[i] = rand() % 100;
        arr2[i] = rand() % 100;
    }

    // Sort arr1 using bubble sort
    start = clock();
    for (i = 0; i < SIZE - 1; i++) {
        for (j = 0; j < SIZE - i - 1; j++) {
            if (arr1[j] > arr1[j + 1]) {
                int temp = arr1[j];
                arr1[j] = arr1[j + 1];
                arr1[j + 1] = temp;
            }
        }
    }
    end = clock();
    printf("Time taken for bubble sort: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Sort arr2 using quicksort
    start = clock();
    quicksort(arr2, 0, SIZE - 1);
    end = clock();
    printf("Time taken for quicksort: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Free memory
    free(arr1);
    free(arr2);

    return 0;
}

void quicksort(int *arr, int low, int high) {
    int i = low, j = high;
    int temp;
    int pivot = arr[(low + high) / 2];

    // Partition
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j) {
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    // Recursion
    if (low < j)
        quicksort(arr, low, j);
    if (i < high)
        quicksort(arr, i, high);
}