//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Function to find the maximum element in an array
int findMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 0; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    int max = findMax(arr, n);
    int bucketSize = max / n;
    int *bucket[n];

    // Create an empty bucket for each element
    for (int i = 0; i < n; i++) {
        bucket[i] = (int *)malloc(sizeof(int) * bucketSize);
    }

    // Place each element in its respective bucket
    for (int i = 0; i < n; i++) {
        int index = arr[i] / bucketSize;
        bucket[index] = (int *)realloc(bucket[index], sizeof(int) * (1 + bucketSize));
        bucket[index][arr[i] % bucketSize] = arr[i];
    }

    // Concatenate all the buckets to obtain the sorted array
    int j = 0;
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < bucketSize; k++) {
            if (bucket[i][k]!= 0) {
                arr[j++] = bucket[i][k];
            }
        }
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function
int main() {
    int arr[] = { 5, 3, 8, 1, 9, 2, 7, 4, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Perform bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}