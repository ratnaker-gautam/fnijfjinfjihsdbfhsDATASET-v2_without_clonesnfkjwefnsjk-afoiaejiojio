//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define SORTER_ARRAY_SIZE 100
#define SORTER_THRESHOLD 5

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using quicksort
void quicksort(int arr[], int low, int high) {
    int i, j, pivot;

    // If the length of the array is 1 or less, return
    if (low >= high) return;

    // Partition the array into two parts: less than and greater than the pivot
    pivot = arr[low];
    for (i = low + 1; i <= high; i++) {
        if (arr[i] <= pivot) {
            swap(arr, i, low + 1);
        }
    }

    // Recursively sort the left and right partitions
    quicksort(arr, low, low + 1);
    quicksort(arr, high - 1, high);
}

int main() {
    int arr[SORTER_ARRAY_SIZE] = {0};
    int i, j, k;
    clock_t start, end;

    // Initialize the array with random numbers
    for (i = 0; i < SORTER_ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Display the unsorted array
    for (i = 0; i < SORTER_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using quicksort
    start = clock();
    quicksort(arr, 0, SORTER_ARRAY_SIZE - 1);
    end = clock();

    // Display the sorted array
    for (i = 0; i < SORTER_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate and display the time taken for sorting
    double time_taken = (end - start) / CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", time_taken);

    return 0;
}