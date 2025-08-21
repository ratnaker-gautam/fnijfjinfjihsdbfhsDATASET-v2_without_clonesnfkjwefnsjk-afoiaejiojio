//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using quicksort
void quicksort(int arr[], int low, int high) {
    int i, j, pivot, temp;

    // If the length of the array is 1 or less, return
    if (low >= high) return;

    // Partition the array into two halves
    pivot = arr[low];
    i = low + 1;
    j = high;

    // Find the first element greater than the pivot
    while (i < j && arr[i] <= pivot) {
        i++;
    }

    // Find the last element less than or equal to the pivot
    while (j > i && arr[j] > pivot) {
        j--;
    }

    // Swap the partitioned halves
    swap(arr[i], arr[j]);

    // Recursively sort the two halves
    if (i < j) {
        quicksort(arr, low, i - 1);
        quicksort(arr, i + 1, high);
    }
}

int main() {
    int arr[5] = { 4, 2, 7, 1, 3 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Display the initial array
    printf("Initial Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using quicksort
    quicksort(arr, 0, n - 1);

    // Display the sorted array
    printf("Sorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}