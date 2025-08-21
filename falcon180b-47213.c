//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Function to print the elements of an array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Recursive function to perform merge sort
void mergeSort(int arr[], int left, int right) {
    int mid;

    // Base case
    if (left >= right)
        return;

    // Divide the array into two halves
    mid = left + (right - left) / 2;

    // Sort the first and second halves
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    // Merge the sorted halves
    int i = left, j = mid + 1, k = 0;
    int temp[100];
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }
    while (i <= mid)
        temp[k++] = arr[i++];
    while (j <= right)
        temp[k++] = arr[j++];
    for (i = left; i <= right; i++)
        arr[i] = temp[i - left];
}

// Function to call merge sort
void optimizeBoot(int arr[], int size) {
    mergeSort(arr, 0, size - 1);
    printArray(arr, size);
}

// Main function
int main() {
    int arr[] = { 12, 11, 13, 5, 6, 7 };
    int size = sizeof(arr) / sizeof(arr[0]);
    printf("Original Array:\n");
    printArray(arr, size);
    optimizeBoot(arr, size);
    return 0;
}