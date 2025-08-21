//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array of integers using quicksort
void quicksort(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    int j = high;

    // Partition the array
    while (i <= j) {
        while (arr[i] < pivot) {
            i++;
        }
        while (arr[j] > pivot) {
            j--;
        }

        // Swap elements before and after the pivot
        if (i <= j) {
            swap(&arr[i], &arr[j]);
        }
    }

    // Recursively sort the left and right parts of the array
    if (low < j) {
        quicksort(arr, low, j);
    }
    if (i < high) {
        quicksort(arr, i, high);
    }
}

// Main function to sort the array
void sort(int arr[], int n) {
    int i, j;

    // Choose the first element as the pivot
    int pivot = arr[0];

    // Partition the array
    for (i = 1; i < n; i++) {
        if (arr[i] < pivot) {
            swap(&arr[i], &arr[0]);
        }
    }

    // Recursively sort the left and right parts of the array
    quicksort(arr, 0, i - 1);
    quicksort(arr, i + 1, n - 1);
}

int main() {
    int arr[5] = { 3, 1, 2, 6, 4 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Sort the array
    sort(arr, n);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}