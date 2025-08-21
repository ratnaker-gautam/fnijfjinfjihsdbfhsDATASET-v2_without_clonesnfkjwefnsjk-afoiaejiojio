//Falcon-180B DATASET v1.0 Category: Recursive ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Function to print the elements of an array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to merge two sorted arrays
void merge(int arr1[], int size1, int arr2[], int size2) {
    int i, j, k;
    int temp[size1 + size2];
    int index = 0;

    // Copy the elements of arr1 into temp
    for (i = 0; i < size1; i++) {
        temp[index++] = arr1[i];
    }

    // Copy the elements of arr2 into temp
    for (j = 0; j < size2; j++) {
        temp[index++] = arr2[j];
    }

    // Copy the elements of temp back into arr1
    for (k = 0; k < size1 + size2; k++) {
        arr1[k] = temp[k];
    }
}

// Function to perform merge sort recursively
void mergeSort(int arr[], int left, int right) {
    int mid;
    if (left < right) {
        mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, mid - left + 1, arr, right - mid);
    }
}

int main() {
    int arr[] = {12, 11, 13, 5, 6, 7};
    int size = sizeof(arr) / sizeof(arr[0]);
    int i;

    // Print the original array
    printf("Original array:\n");
    printArray(arr, size);

    // Perform merge sort
    mergeSort(arr, 0, size - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    printArray(arr, size);

    return 0;
}