//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Function to find the maximum value in an array
int findMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to perform Bucket Sort
void bucketSort(int arr[], int n) {
    // Create an array of buckets
    int bucketSize = findMax(arr, n);
    int buckets[bucketSize + 1];

    // Initialize all buckets to zero
    for (int i = 0; i <= bucketSize; i++) {
        buckets[i] = 0;
    }

    // Count the number of elements in each bucket
    for (int i = 0; i < n; i++) {
        buckets[arr[i]]++;
    }

    // Sort the elements in each bucket
    for (int i = 0; i <= bucketSize; i++) {
        while (buckets[i] > 0) {
            printf("%d ", i);
            buckets[i]--;
        }
    }
}

// Driver code to test the Bucket Sort function
int main() {
    int arr[] = { 5, 3, 1, 7, 4, 1, 2, 8, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\nSorted array: ");
    bucketSort(arr, n);

    return 0;
}