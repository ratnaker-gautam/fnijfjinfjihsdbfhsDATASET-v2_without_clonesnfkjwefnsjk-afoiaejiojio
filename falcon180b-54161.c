//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: thoughtful
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define NUM_ELEMENTS 1000000
#define MAX_VALUE 1000000

int main() {
    int *arr = (int *) malloc(NUM_ELEMENTS * sizeof(int));
    int i;

    // Populate array with random integers
    srand(time(NULL));
    for (i = 0; i < NUM_ELEMENTS; i++) {
        arr[i] = rand() % MAX_VALUE;
    }

    // Sort array using quicksort algorithm
    int partition(int *arr, int low, int high) {
        int pivot = arr[high];
        int i = (low - 1);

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
        return (i + 1);
    }

    void quickSort(int *arr, int low, int high) {
        if (low < high) {
            int pi = partition(arr, low, high);

            quickSort(arr, low, pi - 1);
            quickSort(arr, pi + 1, high);
        }
    }

    quickSort(arr, 0, NUM_ELEMENTS - 1);

    // Measure sorting time
    clock_t start = clock();
    quickSort(arr, 0, NUM_ELEMENTS - 1);
    clock_t end = clock();

    double elapsed_time = (double) (end - start) / CLOCKS_PER_SEC;
    printf("Time taken to sort %d elements: %.6f seconds\n", NUM_ELEMENTS, elapsed_time);

    // Free memory
    free(arr);
    return 0;
}