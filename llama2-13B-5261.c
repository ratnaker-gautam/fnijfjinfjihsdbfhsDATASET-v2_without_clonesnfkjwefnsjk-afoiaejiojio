//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 1000
#define SWAP_THRESHOLD 50

void quicksort(int arr[], int low, int high);
void insertion_sort(int arr[], int low, int high);

int main() {
    int arr[MAX_ARRAY_SIZE] = {0};
    int n = sizeof(arr) / sizeof(arr[0]);
    clock_t start, end;

    // Initialize array with random numbers
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    // Perform 1000 iterations of sorting with different algorithms
    for (int i = 0; i < 1000; i++) {
        start = clock();
        if (i % 2 == 0) {
            quicksort(arr, 0, n - 1);
        } else {
            insertion_sort(arr, 0, n - 1);
        }
        end = clock();

        // Print timing information
        printf("Algorithm %d took %lf seconds\n", i % 2, (double)(end - start) / CLOCKS_PER_SEC);
    }

    return 0;
}

void quicksort(int arr[], int low, int high) {
    int i, j, pivot, temp;

    // Choose the pivot element
    pivot = arr[low];

    // Partition the array into two parts: elements less than pivot and elements greater than pivot
    for (i = low + 1; i <= high; i++) {
        if (arr[i] < pivot) {
            swap(&arr[i], &arr[low]);
            low++;
        }
    }

    // Recursively sort the two partitions
    if (low < high) {
        quicksort(arr, low, high);
    }
    if (low < high) {
        quicksort(arr, low, high);
    }
}

void insertion_sort(int arr[], int low, int high) {
    int i, j, temp;

    // Loop through the array, inserting elements in their proper position
    for (i = low + 1; i <= high; i++) {
        // Find the proper position for the current element
        for (j = low; j > i - SWAP_THRESHOLD && arr[j] > arr[i]; j--) {
            // Swap the current element with the previous element
            swap(&arr[j], &arr[i]);
        }
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}