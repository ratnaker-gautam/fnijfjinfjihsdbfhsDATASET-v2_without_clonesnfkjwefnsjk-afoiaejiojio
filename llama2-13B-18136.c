//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array of integers
void sort(int arr[], int low, int high) {
    int mid = (low + high) / 2;

    // Base case: If the length of the array is 1 or less, return
    if (low >= high) return;

    // Partition the array into two halves
    swap(arr[mid], arr[low]);
    int i = low + 1;
    int j = high;

    // Loop until the partition is complete
    while (i <= j) {
        // Find the first unsorted element in the left half
        while (i < j && arr[i] <= arr[mid]) i++;

        // Find the first unsorted element in the right half
        while (i < j && arr[j] > arr[mid]) j--;

        // Swap the unsorted elements
        if (i < j) {
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }

    // Recursively sort the left and right halves
    sort(arr, low, i - 1);
    sort(arr, j + 1, high);
}

int main() {
    int arr[5] = { 4, 2, 7, 1, 3 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Print the unsorted array
    printf("Before sorting: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    // Sort the array
    sort(arr, 0, n - 1);

    // Print the sorted array
    printf("After sorting: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    return 0;
}