//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array in ascending order
void sort(int arr[], int low, int high) {
    if (low < high) {
        // Find the pivot element
        int pivot = arr[low];

        // Partition the array into three parts:
        //  1. Elements less than the pivot
        //  2. The pivot element
        //  3. Elements greater than the pivot
        int i = low + 1;
        int j = high - 1;

        // Swap elements until the partition is complete
        while (i < j) {
            if (arr[i] < pivot) {
                swap(&arr[i], &arr[j]);
                i++;
                j--;
            }
        }

        // Recursively sort the left and right partitions
        sort(arr, low, i - 1);
        sort(arr, i + 1, high);
    }
}

int main() {
    int arr[5] = { 8, 3, 6, 2, 1 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Sort the array in ascending order
    sort(arr, 0, n - 1);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}