//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort an array using insertion sort
void insertion_sort(int arr[], int low, int high) {
    int i, j, temp;

    // Loop until high index is reached
    for (i = low + 1; i <= high; i++) {
        // Find the right position for the current element
        for (j = low; j < i; j++) {
            if (arr[j] > arr[i]) {
                break;
            }
        }

        // Swap the current element with the right position
        swap(arr, j, i);
    }
}

int main() {
    int arr[MAX_ARRAY_SIZE] = {4, 2, 7, 1, 3};
    int low = 0;
    int high = sizeof(arr) / sizeof(arr[0]) - 1;

    // Print the original array
    printf("Original array: ");
    for (int i = 0; i < high; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using insertion sort
    insertion_sort(arr, low, high);

    // Print the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < high; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}