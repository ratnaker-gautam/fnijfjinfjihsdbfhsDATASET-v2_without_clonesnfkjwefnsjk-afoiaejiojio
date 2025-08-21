//Code Llama-13B DATASET v1.0 Category: Bucket Sort Implementation ; Style: innovative
/*
 * C Bucket Sort Implementation Example
 *
 * This program sorts an array of integers using the Bucket Sort algorithm.
 * The array is first divided into buckets based on their value range.
 * Each bucket is then sorted using a simple insertion sort.
 */

#include <stdio.h>
#include <stdlib.h>

// Function to sort an array using the Bucket Sort algorithm
void bucketSort(int arr[], int n) {
    // Find the maximum value in the array
    int maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }

    // Create an array of buckets to store the elements
    int** buckets = malloc(sizeof(int*) * (maxVal + 1));
    for (int i = 0; i <= maxVal; i++) {
        buckets[i] = malloc(sizeof(int) * n);
    }

    // Distribute the elements into the buckets
    for (int i = 0; i < n; i++) {
        int index = arr[i] % (maxVal + 1);
        buckets[index][0] = arr[i];
    }

    // Sort each bucket using insertion sort
    for (int i = 0; i <= maxVal; i++) {
        int size = 0;
        for (int j = 0; j < n; j++) {
            if (buckets[i][j] != 0) {
                size++;
            }
        }
        insertionSort(buckets[i], size);
    }

    // Combine the sorted buckets into the original array
    int index = 0;
    for (int i = 0; i <= maxVal; i++) {
        for (int j = 0; j < n; j++) {
            if (buckets[i][j] != 0) {
                arr[index] = buckets[i][j];
                index++;
            }
        }
    }

    // Free the memory allocated for the buckets
    for (int i = 0; i <= maxVal; i++) {
        free(buckets[i]);
    }
    free(buckets);
}

// Function to sort an array using the Insertion Sort algorithm
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int arr[] = {5, 2, 4, 6, 1, 3};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}