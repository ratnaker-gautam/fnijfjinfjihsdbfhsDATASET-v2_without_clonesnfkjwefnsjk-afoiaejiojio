//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define ARRAY_SIZE 10

// Function to sort the array in ascending order
void sortArray(int arr[], int size) {
    int i, j, temp;

    // Check if the size of the array is zero
    if (size == 0) {
        return;
    }

    // Find the middle element of the array
    int mid = size / 2;

    // Swap the middle element with the first element
    swap(arr[0], arr[mid]);

    // Recursively sort the left and right halves
    sortArray(arr, mid);
    sortArray(arr + mid + 1, size - mid);

    // Swap the left and right halves
    swap(arr[mid], arr[size - 1]);
}

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int arr[ARRAY_SIZE] = {3, 1, 2, 6, 4};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Call the sorting function
    sortArray(arr, size);

    // Print the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}