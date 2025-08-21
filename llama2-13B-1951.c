//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Structure to hold a single comparison
typedef struct {
    int key;  // Key to compare
    int index;  // Index of the element in the array
} comparison;

// Function to perform the comparison and swap
void swap_elements(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using selection sort
void sort_array(int arr[], int n) {
    int i, j, min_index;

    // Loop through the array n-1 times
    for (i = 0; i < n - 1; i++) {
        // Find the smallest element in the unsorted portion
        min_index = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }

        // Swap the smallest element with the first element of the unsorted portion
        swap_elements(arr, min_index, i);
    }
}

int main() {
    int arr[ARRAY_SIZE] = {54, 21, 87, 36, 19, 42, 68, 27, 13};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Initialize a random number generator
    srand(time(NULL));

    // Shuffle the array
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        swap_elements(arr, i, j);
    }

    // Sort the array using selection sort
    sort_array(arr, n);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}