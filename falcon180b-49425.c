//Falcon-180B DATASET v1.0 Category: Recursive ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Function to print an array in reverse order
void printReverse(int arr[], int size) {
    int i;
    for (i = size - 1; i >= 0; i--)
        printf("%d ", arr[i]);
    printf("\n");
}

// Recursive function to perform merge sort
void mergeSort(int arr[], int left, int right) {
    int mid;

    // Base case: if the array has only one element or is empty, it's already sorted
    if (left >= right)
        return;

    // Divide the array into two halves
    mid = left + (right - left) / 2;

    // Recursively sort the left half
    mergeSort(arr, left, mid);

    // Recursively sort the right half
    mergeSort(arr, mid + 1, right);

    // Merge the sorted halves back together
    merge(arr, left, mid, right);
}

// Recursive function to merge two sorted halves of an array
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1, n2;

    // Calculate the sizes of the two halves
    n1 = mid - left + 1;
    n2 = right - mid;

    // Create temporary arrays to hold the two halves
    int L[n1], R[n2];

    // Copy the data from the original array into the temporary arrays
    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // Merge the temporary arrays back into the original array
    i = 0; // Initial index of first subarray
    j = 0; // Initial index of second subarray
    k = left; // Initial index of merged subarray
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    // Copy the remaining elements of L[], if any
    while (i < n1)
        arr[k++] = L[i++];

    // Copy the remaining elements of R[], if any
    while (j < n2)
        arr[k++] = R[j++];
}

// Main function
int main() {
    int arr[] = { 12, 11, 13, 5, 6, 7 };
    int arr_size = sizeof(arr) / sizeof(arr[0]);

    // Print the original array
    printf("Original array:\n");
    printReverse(arr, arr_size);

    // Sort the array using merge sort
    mergeSort(arr, 0, arr_size - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    printReverse(arr, arr_size);

    return 0;
}