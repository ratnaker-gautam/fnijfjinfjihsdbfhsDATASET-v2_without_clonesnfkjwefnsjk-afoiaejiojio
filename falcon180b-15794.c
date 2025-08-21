//Falcon-180B DATASET v1.0 Category: Recursive ; Style: portable
#include <stdio.h>
#include <stdlib.h>

// Function to print an array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Recursive function to perform merge sort
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Function to merge two sorted arrays
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int L[n1], R[n2];
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}

// Function to read an array from user input
void readArray(int arr[], int size) {
    int i;
    printf("Enter %d integers:\n", size);
    for (i = 0; i < size; i++)
        scanf("%d", &arr[i]);
}

int main() {
    int size;
    printf("Enter the size of the array:\n");
    scanf("%d", &size);
    int arr[size];
    readArray(arr, size);
    printf("Array before sorting:\n");
    printArray(arr, size);
    mergeSort(arr, 0, size - 1);
    printf("Array after sorting:\n");
    printArray(arr, size);
    return 0;
}