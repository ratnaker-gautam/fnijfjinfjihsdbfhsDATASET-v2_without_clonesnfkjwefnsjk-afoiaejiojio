//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

// A function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// A function to sort the array using selection sort
void sort(int arr[], int n) {
    int i, j, min_idx;

    // Loop until the end of the array
    for (i = 0; i < n - 1; i++) {
        // Find the smallest element in the unsorted portion of the array
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }

        // Swap the smallest element with the first element of the unsorted portion
        swap(arr, min_idx, i);
    }
}

// The main function
int main() {
    int arr[MAX_ARRAY_SIZE] = { 5, 2, 9, 1, 3, 6, 4, 8, 2, 7 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Generate a random shuffle of the array
    for (int i = 0; i < n; i++) {
        int random = rand() % n;
        swap(arr, i, random);
    }

    // Sort the array using selection sort
    sort(arr, n);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}