//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using insertion sort
void insertion_sort(int arr[], int len) {
    int i, j, key;

    // Loop through the array
    for (i = 1; i < len; i++) {
        // Find the right position for the current element
        for (j = i - 1; j >= 0 && arr[j] > arr[i]; j--) {
            // Swap the current element with its right position
            swap(arr, j, i);
        }
    }
}

// Function to randomize the array
void randomize(int arr[], int len) {
    int i;

    // Loop through the array
    for (i = 0; i < len; i++) {
        // Generate a random number between 0 and the array size
        arr[i] = rand() % len;
    }
}

int main() {
    int arr[MAX_ARRAY_SIZE];
    int len = sizeof(arr) / sizeof(arr[0]);

    // Randomize the array
    randomize(arr, len);

    // Sort the array using insertion sort
    insertion_sort(arr, len);

    // Print the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}