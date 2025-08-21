//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array of integers
void sort(int arr[], int low, int high) {
    if (low < high) {
        // Find the middle element
        int mid = (low + high) / 2;

        // Partition the array
        partition(arr, low, high, mid);

        // Recursively sort the left and right parts
        sort(arr, low, mid - 1);
        sort(arr, mid + 1, high);
    }
}

// Function to partition the array
void partition(int arr[], int low, int high, int pivot) {
    int i, j;

    // Find the index of the first element greater than the pivot
    for (i = low + 1; i <= high; i++) {
        if (arr[i] > pivot) {
            // Find the index of the first element less than or equal to the pivot
            j = i - 1;

            // Swap the elements
            while (j >= low && arr[j] < pivot) {
                j--;
            }
            swap(arr[i], arr[j]);
        }
    }
}

int main() {
    int arr[5] = { 3, 6, 1, 8, 2 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Sort the array
    sort(arr, 0, n - 1);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}