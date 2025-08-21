//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

int main() {
    int i;
    int array[ARRAY_SIZE];
    clock_t start, end;

    // Initialize array with random values
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 10;
    }

    // Sort the array using quicksort
    start = clock();
    quicksort(array, 0, ARRAY_SIZE - 1);
    end = clock();

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Calculate and print execution time
    double cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Execution time: %f seconds\n", cpu_time_used);

    return 0;
}

// Quicksort implementation
void quicksort(int arr[], int low, int high) {
    int i = low, j = high;
    int tmp;
    int pivot = arr[(low + high) / 2];

    // Partition
    while (i <= j) {
        while (arr[i] < pivot) {
            i++;
        }
        while (arr[j] > pivot) {
            j--;
        }
        if (i <= j) {
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    // Recursion
    if (low < j) {
        quicksort(arr, low, j);
    }
    if (i < high) {
        quicksort(arr, i, high);
    }
}