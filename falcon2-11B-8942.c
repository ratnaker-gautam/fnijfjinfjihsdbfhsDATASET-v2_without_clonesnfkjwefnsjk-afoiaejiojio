//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Define the bucket size
#define BUCKET_SIZE 10

// Function to sort the array using bucket sort
void bucketSort(int arr[], int n) {
    int i, j, k, temp;
    int bucket[BUCKET_SIZE] = {0}; // Array to store the elements of each bucket
    
    // Divide the array into buckets
    for (i = 0; i < n; i++) {
        bucket[arr[i] / BUCKET_SIZE]++;
    }
    
    // Merge the buckets
    for (i = 1; i < BUCKET_SIZE; i++) {
        for (j = 0; j < bucket[i]; j++) {
            for (k = i; k > 0 && arr[k - 1] < arr[j]; k--) {
                arr[k] = arr[k - 1];
            }
            arr[k] = arr[j];
        }
    }
}

// Function to print the array
void printArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {5, 1, 4, 3, 2, 6, 8, 7, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original array:\n");
    printArray(arr, n);
    
    bucketSort(arr, n);
    
    printf("\nSorted array:\n");
    printArray(arr, n);
    
    return 0;
}