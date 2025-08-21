//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_N 1000000

int main(int argc, char *argv[]) {
    int n = MAX_N;
    int *arr;
    int i;
    clock_t start, end;

    // Allocate memory for array
    arr = (int *)malloc(n * sizeof(int));

    // Initialize array with random values
    srand(time(NULL));
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 10;
    }

    // Sort array using quicksort
    start = clock();
    quicksort(arr, 0, n-1);
    end = clock();

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate and print execution time
    double cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Execution time: %.2f seconds\n", cpu_time_used);

    // Free memory allocated for array
    free(arr);

    return 0;
}

// Quicksort function
void quicksort(int arr[], int low, int high) {
    int pivot;
    int i, j;

    if (low < high) {
        pivot = partition(arr, low, high);

        quicksort(arr, low, pivot - 1);
        quicksort(arr, pivot + 1, high);
    }
}

// Partition function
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