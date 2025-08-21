//Falcon2-11B DATASET v1.0 Category: Sorting ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Function to sort an array of integers using insertion sort
void insertionSort(int arr[], int n) {
    int i, j, key;

    // Traverse through 1 to n-1 elements
    for (i = 1; i < n; i++) {
        key = arr[i];  // Store the current element

        // Move elements of arr[0..i-1], that are greater than key, to one position ahead of their current position
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }

        // Insert the key into its correct position
        arr[j + 1] = key;
    }
}

// Function to print an array of integers
void printArray(int arr[], int n) {
    int i;

    printf("Sorted array: \n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    // Define an array of integers
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Print the original array
    printf("Original array: \n");
    printArray(arr, n);

    // Sort the array using insertion sort
    insertionSort(arr, n);

    // Print the sorted array
    printf("\nSorted array: \n");
    printArray(arr, n);

    return 0;
}