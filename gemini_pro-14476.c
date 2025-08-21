//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUCKETS 10

// Function to sort the input array using bucket sort
void bucketSort(int arr[], int n) {
    // Create n empty buckets
    int buckets[MAX_BUCKETS][n];

    // Initialize all buckets to empty
    for (int i = 0; i < MAX_BUCKETS; i++) {
        for (int j = 0; j < n; j++) {
            buckets[i][j] = 0;
        }
    }

    // Distribute elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / MAX_BUCKETS;
        buckets[bucketIndex][i] = arr[i];
    }

    // Sort each bucket using insertion sort
    for (int i = 0; i < MAX_BUCKETS; i++) {
        for (int j = 1; j < n; j++) {
            int key = buckets[i][j];
            int k = j - 1;
            while (k >= 0 && buckets[i][k] > key) {
                buckets[i][k + 1] = buckets[i][k];
                k--;
            }
            buckets[i][k + 1] = key;
        }
    }

    // Gather all elements back into the original array
    int index = 0;
    for (int i = 0; i < MAX_BUCKETS; i++) {
        for (int j = 0; j < n; j++) {
            if (buckets[i][j] != 0) {
                arr[index++] = buckets[i][j];
            }
        }
    }
}

// Function to print the sorted array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Driver code to test the bucket sort function
int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: ");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}