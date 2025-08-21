//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array of integers
void sort(int arr[], int low, int high) {
    if (low < high) {
        // Find the middle index
        int mid = (low + high) / 2;

        // Partition the array into two halves
        sort(arr, low, mid);
        sort(arr, mid + 1, high);

        // Merge the two halves
        merge(arr, low, mid, high);
    }
}

// Function to merge two halves of an array
void merge(int arr[], int low, int mid, int high) {
    int left[mid - low + 1];
    int right[high - mid];
    int i, j, k;

    // Copy the left and right halves into separate arrays
    for (i = low; i <= mid; i++) {
        left[i - low] = arr[i];
    }
    for (j = mid + 1; j <= high; j++) {
        right[j - mid] = arr[j];
    }

    // Merge the two arrays into one
    i = low;
    j = 0;
    k = low;

    while (i <= mid && j <= high) {
        if (left[i - low] <= right[j - mid]) {
            arr[k++] = left[i - low];
        } else {
            arr[k++] = right[j - mid];
        }

        i++;
        j++;
    }

    // Copy any remaining elements from the left and right arrays
    while (i <= mid) {
        arr[k++] = left[i - low];
        i++;
    }
    while (j <= high) {
        arr[k++] = right[j - mid];
        j++;
    }
}

int main() {
    int arr[10] = { 4, 2, 7, 1, 3, 6, 5, 8, 2, 9 };
    int low = 0;
    int high = sizeof(arr) / sizeof(arr[0]) - 1;

    // Sort the array
    sort(arr, low, high);

    // Print the sorted array
    for (int i = 0; i < sizeof(arr) / sizeof(arr[0]); i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}