//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n = 1000000;
    int i;
    double start_time, end_time;
    int *array;

    // Allocate memory for the array
    array = (int *) malloc(n * sizeof(int));

    // Initialize the array with random values
    srand(time(NULL));
    for (i = 0; i < n; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort
    start_time = clock();
    quicksort(array, 0, n - 1);
    end_time = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Free the memory allocated for the array
    free(array);

    // Calculate the time taken for sorting
    double time_taken = (double) (end_time - start_time) / CLOCKS_PER_SEC;
    printf("Time taken for sorting: %lf seconds\n", time_taken);

    return 0;
}

// Quicksort function
void quicksort(int arr[], int low, int high) {
    int i = low, j = high;
    int pivot = arr[(low + high) / 2];

    // Partition
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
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
    if (low < j)
        quicksort(arr, low, j);
    if (i < high)
        quicksort(arr, i, high);
}