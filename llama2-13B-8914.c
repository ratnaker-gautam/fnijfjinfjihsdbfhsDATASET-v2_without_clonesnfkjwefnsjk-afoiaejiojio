//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using bubble sort
void bubble_sort(int arr[], int n) {
    int i, j, temp;

    // Loop until the array is sorted
    for (i = 0; i < n - 1; i++) {
        // Loop through the array from i to n-1
        for (j = i + 1; j < n; j++) {
            // Check if the current element is greater than the previous one
            if (arr[j] > arr[i]) {
                // Swap the current element with the previous one
                swap(&arr[j], &arr[i]);
            }
        }
    }
}

// Function to print the sorted array
void print_array(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    // Generate a random array of integers
    int arr[MAX_ARRAY_SIZE];
    srand(time(NULL));
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Print the unsorted array
    print_array(arr, MAX_ARRAY_SIZE);

    // Sort the array using bubble sort
    bubble_sort(arr, MAX_ARRAY_SIZE);

    // Print the sorted array
    print_array(arr, MAX_ARRAY_SIZE);

    return 0;
}