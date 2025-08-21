//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using selection sort
void sort(int arr[ARRAY_SIZE]) {
    int i, j, min_idx, temp;

    // Loop until the array is sorted
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        // Find the smallest element in the unsorted portion of the array
        min_idx = i;
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }

        // Swap the smallest element with the first element of the unsorted portion
        swap(arr[min_idx], arr[i]);
    }
}

// Main function
int main() {
    // Generate a random array of integers
    srand(time(NULL));
    int arr[ARRAY_SIZE] = {0};
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using selection sort
    sort(arr);

    // Print the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}