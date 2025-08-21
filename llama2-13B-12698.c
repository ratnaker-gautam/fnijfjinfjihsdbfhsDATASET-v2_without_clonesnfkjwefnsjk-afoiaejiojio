//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort an array using bubble sort
void bubble_sort(int arr[], int n) {
    int i, j, flag = 1;

    // Loop until flag is 0
    while (flag) {
        flag = 0;

        // Loop through the array
        for (i = 0; i < n - 1; i++) {
            // Check if current element is less than the next element
            if (arr[i] > arr[i + 1]) {
                // Swap the current element with the next element
                swap(arr, i, i + 1);
                flag = 1;
            }
        }
    }
}

int main() {
    int arr[MAX_LENGTH] = {3, 1, 4, 1, 5, 9, 2, 6, 3};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Print the unsorted array
    printf("Unsorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using bubble sort
    bubble_sort(arr, n);

    // Print the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}