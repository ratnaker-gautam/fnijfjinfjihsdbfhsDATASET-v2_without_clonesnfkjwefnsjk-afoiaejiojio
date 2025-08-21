//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int i;
    int *arr;
    double start_time, end_time;
    int sum = 0;

    // Allocate memory for the array
    arr = (int *)malloc(MAX_SIZE * sizeof(int));

    // Initialize the array with random values
    srand(time(0));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using quicksort
    start_time = clock();
    quicksort(arr, 0, MAX_SIZE - 1);
    end_time = clock();

    // Calculate the sum of the sorted array
    for (i = 0; i < MAX_SIZE; i++) {
        sum += arr[i];
    }

    // Print the time taken and the sum of the sorted array
    printf("Time taken: %.6f seconds\n", (end_time - start_time) / CLOCKS_PER_SEC);
    printf("Sum of the sorted array: %d\n", sum);

    // Free the memory allocated for the array
    free(arr);

    return 0;
}

// Quicksort function
void quicksort(int arr[], int left, int right) {
    int i = left, j = right;
    int tmp;
    int pivot = arr[(left + right) / 2];

    // Partition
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

    // Recursion
    if (left < j)
        quicksort(arr, left, j);
    if (i < right)
        quicksort(arr, i, right);
}