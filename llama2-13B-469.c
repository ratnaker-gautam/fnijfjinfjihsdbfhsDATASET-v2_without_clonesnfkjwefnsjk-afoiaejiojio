//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

// Function to sort the array using quicksort
void quicksort(int arr[], int low, int high) {
    int i, j, pivot;

    // Choose the pivot element
    pivot = arr[low];

    // Partition the array into two parts: elements less than pivot and elements greater than pivot
    for (i = low + 1; i <= high; i++) {
        if (arr[i] < pivot) {
            // Elements less than pivot
            swap(arr[i], arr[low]);
            low++;
        }
    }

    // Recursively sort the two partitions
    if (low < high) {
        quicksort(arr, low, high - 1);
    }
    if (low < high - 1) {
        quicksort(arr, high - 1, low);
    }
}

// Function to swap two elements in the array
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int arr[MAX_ARRAY_SIZE] = {8, 3, 1, 5, 2, 7, 4, 6};
    int i, j, n = sizeof(arr) / sizeof(arr[0]);

    // Generate a random shuffle of the array
    for (i = 0; i < n; i++) {
        int rnd = rand() % n;
        swap(arr[i], arr[rnd]);
    }

    // Print the unsorted array
    printf("Unsorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using quicksort
    quicksort(arr, 0, n - 1);

    // Print the sorted array
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}