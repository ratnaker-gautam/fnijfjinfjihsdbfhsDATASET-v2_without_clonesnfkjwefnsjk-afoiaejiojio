//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int *arr = (int *) malloc(MAX_SIZE * sizeof(int));
    int size = 0;
    int i;

    // Populate array with random integers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort array using quicksort
    clock_t start = clock();
    quicksort(arr, 0, size - 1);
    clock_t end = clock();
    double time_taken = (double) (end - start) / CLOCKS_PER_SEC;

    printf("Sorted array: ");
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Time taken: %.6f seconds\n", time_taken);

    free(arr);
    return 0;
}

void quicksort(int *arr, int low, int high) {
    int i = low, j = high;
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
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    // Recursively sort left and right partitions
    if (low < j) {
        quicksort(arr, low, j);
    }
    if (i < high) {
        quicksort(arr, i, high);
    }
}