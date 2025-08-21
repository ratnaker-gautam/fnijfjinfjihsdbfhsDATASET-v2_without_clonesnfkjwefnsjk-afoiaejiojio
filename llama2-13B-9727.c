//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

// Function to sort an array of integers using quicksort
void quicksort(int arr[], int low, int high) {
    int i, j, pivot, temp;

    // If the length of the array is 1 or less, return
    if (low >= high) return;

    // Partition the array into two subarrays
    pivot = partition(arr, low, high);

    // Recursively sort the two subarrays
    quicksort(arr, low, pivot-1);
    quicksort(arr, pivot+1, high);
}

// Function to partition the array into two subarrays
int partition(int arr[], int low, int high) {
    int pivot, i, j;

    // Choose the pivot element
    pivot = arr[low];

    // Move elements less than the pivot to the left
    for (i = low + 1; i <= high; i++) {
        if (arr[i] <= pivot) {
            swap(arr, i, i + 1);
        }
    }

    // Move elements greater than the pivot to the right
    swap(arr, low, high);

    return pivot;
}

// Function to swap two elements in the array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

int main() {
    int arr[MAX_ARRAY_SIZE];
    int i, n;

    // Read the number of elements in the array from the user
    printf("Enter the number of elements in the array: ");
    scanf("%d", &n);

    // Read the elements of the array from the user
    for (i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    // Sort the array using quicksort
    quicksort(arr, 0, n - 1);

    // Print the sorted array
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}