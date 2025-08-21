//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using insertion sort
void insertionSort(int arr[], int n) {
    int i, j, key;

    // Insertion sort loop
    for (i = 1; i < n; i++) {
        // Find the right position for the current element
        for (j = i - 1; j >= 0 && arr[j] > arr[i]; j--) {
            swap(arr, j, i);
        }
    }
}

// Main function
int main() {
    int arr[ARRAY_SIZE] = {0};
    int i, n, key;

    // Generate random numbers and store them in the array
    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = (int) (rand() % 100) + 1;
    }

    // Display the unsorted array
    printf("Unsorted array: ");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using insertion sort
    n = ARRAY_SIZE;
    insertionSort(arr, n);

    // Display the sorted array
    printf("Sorted array: ");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}