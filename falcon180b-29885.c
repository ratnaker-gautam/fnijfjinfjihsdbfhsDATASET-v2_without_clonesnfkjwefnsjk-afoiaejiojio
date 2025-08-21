//Falcon-180B DATASET v1.0 Category: Recursive ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

// function to print an array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// function to merge two sorted arrays
void merge(int arr1[], int size1, int arr2[], int size2) {
    int i = 0, j = 0, k = 0;

    // compare elements of arr1[] and arr2[]
    while (i < size1 && j < size2) {
        if (arr1[i] <= arr2[j])
            arr1[k++] = arr1[i++];
        else
            arr1[k++] = arr2[j++];
    }

    // copy the remaining elements of arr1[], if any
    while (i < size1)
        arr1[k++] = arr1[i++];

    // copy the remaining elements of arr2[], if any
    while (j < size2)
        arr1[k++] = arr2[j++];
}

// function to perform merge sort on an array
void mergeSort(int arr[], int size) {
    if (size < 2)
        return;

    // divide array into two halves
    int mid = size / 2;
    int left[mid], right[size - mid];

    for (int i = 0; i < mid; i++)
        left[i] = arr[i];

    for (int i = mid; i < size; i++)
        right[i - mid] = arr[i];

    // recursively sort the two halves
    mergeSort(left, mid);
    mergeSort(right, size - mid);

    // merge the sorted halves
    merge(arr, size, left, mid);
}

// main function to test the merge sort
int main() {
    int arr[] = { 12, 11, 13, 5, 6, 7 };
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    printArray(arr, size);

    mergeSort(arr, size);

    printf("Sorted array: ");
    printArray(arr, size);

    return 0;
}