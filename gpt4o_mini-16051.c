//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10

// Function to perform Insertion Sort on an individual bucket
void insertionSort(int* arr, int n) {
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

// Recursive function to sort buckets using bucket sort
void bucketSortRecursive(int* arr, int n, int maxVal) {
    // Base case: if only one or zero elements
    if (n <= 1) {
        return;
    }

    // Create buckets
    int bucketCount[BUCKET_COUNT];
    int* buckets[BUCKET_COUNT];
    for (int i = 0; i < BUCKET_COUNT; i++) {
        bucketCount[i] = 0;
    }

    // Initialize buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = (int*)malloc(n * sizeof(int));
    }

    // Distribute input array values into buckets
    for (int i = 0; i < n; i++) {
        int index = (arr[i] * BUCKET_COUNT) / (maxVal + 1);
        if (index >= BUCKET_COUNT) {
            index = BUCKET_COUNT - 1; // Handle edge case
        }
        buckets[index][bucketCount[index]] = arr[i];
        bucketCount[index]++;
    }

    // Sort each bucket and recursively call on non-empty buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (bucketCount[i] > 0) {
            insertionSort(buckets[i], bucketCount[i]);
            bucketSortRecursive(buckets[i], bucketCount[i], maxVal);
        }
    }

    // Merge all buckets back into the original array
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < bucketCount[i]; j++) {
            arr[index++] = buckets[i][j];
        }
    }

    // Free allocated memory for buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i]);
    }
}

// Function to find the maximum value in an array
int findMax(int* arr, int n) {
    int maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
    return maxVal;
}

// Main function to demonstrate Bucket Sort
int main() {
    int arr[] = {29, 25, 3, 49, 9, 37, 21, 43};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int maxVal = findMax(arr, n);
    bucketSortRecursive(arr, n, maxVal);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}