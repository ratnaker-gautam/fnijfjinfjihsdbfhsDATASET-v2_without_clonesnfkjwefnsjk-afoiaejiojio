//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to partition the array into two parts: elements less than the pivot and elements greater than the pivot
void partition(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    int j = high - 1;

    // Move elements less than the pivot to the left
    while (i <= j) {
        if (arr[i] < pivot) {
            swap(arr, i, j);
            i++;
            j--;
        }
    }

    // Move the pivot to the right position
    swap(arr, low, j + 1);
}

// Recursive function to sort the array
void sort(int arr[], int low, int high) {
    if (low >= high) return; // Base case: array is empty

    // Pick a pivot element
    int pivot = arr[low];

    // Partition the array into two parts
    partition(arr, low, high);

    // Recursively sort the two partitions
    sort(arr, low, low + 1);
    sort(arr, high - 1, high);
}

// Main function to test the sorting algorithm
int main() {
    int arr[5] = { 3, 2, 6, 1, 4 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Sort the array using the recursive quicksort algorithm
    sort(arr, 0, n - 1);

    // Print the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}