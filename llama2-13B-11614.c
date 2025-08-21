//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using insertion sort
void insertion_sort(int arr[], int low, int high) {
    int i, j;
    for (i = low + 1; i <= high; i++) {
        // Find the appropriate position for the current element
        for (j = low; j > i - low && arr[j] > arr[i]; j--) {
            swap(arr, j, i);
        }
    }
}

// Function to print the sorted array
void print_array(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[ARRAY_SIZE] = {4, 2, 7, 1, 3};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Generate a random shuffle of the array
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        swap(arr, i, rand() % size);
    }

    // Sort the array using insertion sort
    insertion_sort(arr, 0, size - 1);

    // Print the sorted array
    print_array(arr, size);

    return 0;
}