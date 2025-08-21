//Falcon-180B DATASET v1.0 Category: Recursive ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to print the array
void printArray(int arr[], int size) {
    int i;
    for(i=0; i<size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Function to do the merge sort
void mergeSort(int arr[], int left, int right) {
    int mid;
    if(left < right) {
        mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid+1, right);
        merge(arr, left, mid, right);
    }
}

// Function to merge two subarrays
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int L[n1], R[n2];
    for(i=0; i<n1; i++)
        L[i] = arr[left + i];
    for(j=0; j<n2; j++)
        R[j] = arr[mid + 1 + j];
    i = 0;
    j = 0;
    k = left;
    while(i<n1 && j<n2) {
        if(L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while(i<n1)
        arr[k++] = L[i++];
    while(j<n2)
        arr[k++] = R[j++];
}

// Main function
int main() {
    int n, i;
    printf("Enter the number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter the elements:\n");
    for(i=0; i<n; i++)
        scanf("%d", &arr[i]);
    printf("Original Array:\n");
    printArray(arr, n);
    mergeSort(arr, 0, n-1);
    printf("Sorted Array:\n");
    printArray(arr, n);
    return 0;
}