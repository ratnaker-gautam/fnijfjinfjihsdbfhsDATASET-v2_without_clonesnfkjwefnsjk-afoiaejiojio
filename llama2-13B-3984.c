//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array of integers
void sortIntArray(int arr[], int low, int high) {
    int i, j, temp;

    // Base case: if the length of the array is 1 or less, return
    if (low >= high) return;

    // Partition the array into two halves
    int mid = (low + high) / 2;
    for (i = low; i <= high; i++) {
        if (arr[i] < arr[mid]) {
            swap(&arr[i], &arr[mid]);
        }
    }

    // Recursively sort the two halves
    sortIntArray(arr, low, mid - 1);
    sortIntArray(arr, mid + 1, high);
}

int main() {
    int arr[5] = {4, 2, 7, 1, 3};
    int i;

    // Print the initial array
    for (i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array
    sortIntArray(arr, 0, 4);

    // Print the sorted array
    for (i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}