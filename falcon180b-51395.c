//Falcon-180B DATASET v1.0 Category: Sorting ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Function to perform merge sort recursively
void mergeSort(int arr[], int left, int right) {
    int mid;

    // Find the middle point
    mid = (left + right) / 2;

    // If there is only one element in the array, return
    if (left >= right)
        return;

    // Divide the array into two halves
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    // Merge the two halves
    int i = left, j = mid + 1, k = 0;
    int temp[right - left + 1];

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

    // Copy the merged array to the original array
    for (i = left; i <= right; i++)
        arr[i] = temp[i - left];
}

// Function to print an array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Main function
int main() {
    int arr[] = { 12, 11, 13, 5, 6, 7 };
    int arr_size = sizeof(arr) / sizeof(arr[0]);

    // Perform merge sort
    mergeSort(arr, 0, arr_size - 1);

    // Print the sorted array
    printf("Sorted array: \n");
    printArray(arr, arr_size);

    return 0;
}