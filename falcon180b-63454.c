//Falcon-180B DATASET v1.0 Category: Recursive ; Style: optimized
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

    // Sort the left half
    mergeSort(arr, left, mid);

    // Sort the right half
    mergeSort(arr, mid + 1, right);

    // Merge the two halves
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

    // Copy the merged array back to the original array
    for (i = left; i <= right; i++)
        arr[i] = temp[i - left];
}

// Driver program
int main() {
    int arr[] = { 12, 11, 13, 5, 6, 7 };
    int arr_size = sizeof(arr) / sizeof(arr[0]);

    printf("Given array is \n");
    printArray(arr, arr_size);

    mergeSort(arr, 0, arr_size - 1);

    printf("Sorted array is \n");
    printArray(arr, arr_size);

    return 0;
}