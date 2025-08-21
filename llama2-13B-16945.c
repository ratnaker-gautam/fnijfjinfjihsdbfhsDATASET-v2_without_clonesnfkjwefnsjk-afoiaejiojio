//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Definition of the compare function
int compare(int *a, int *b) {
    return (*a > *b) - (*a < *b);
}

// Recursive sort function
void sort(int arr[], int left, int right) {
    if (left >= right) {
        return; // Base case: no more work to do
    }

    // Partition the array into two halves
    int pivot = partition(arr, left, right);

    // Recursively sort the left and right halves
    sort(arr, left, pivot - 1);
    sort(arr, pivot + 1, right);
}

// Partition function
int partition(int arr[], int left, int right) {
    int pivot = arr[right]; // Choose the largest element as the pivot
    int i = left - 1; // Index of the first element less than or equal to pivot

    // Move elements less than or equal to pivot to the left
    for (int j = left; j <= right; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr, i, j);
        }
    }

    // Move pivot to the right position
    swap(arr, right, i + 1);

    return i + 1; // Return the index of the first element greater than pivot
}

// Swap two elements in the array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

int main() {
    int arr[5] = { 4, 2, 7, 1, 3 };
    int n = sizeof(arr) / sizeof(arr[0]);

    sort(arr, 0, n - 1);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}