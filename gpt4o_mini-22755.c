//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 10

// Function to perform bucket sort
void bucketSort(float arr[], int n) {
    // Check if n is less than or equal to zero
    if (n <= 0) {
        printf("Array length must be greater than zero.\n");
        return;
    }

    // Create an array of buckets
    int i, j;
    float **buckets = (float **)malloc(BUCKET_SIZE * sizeof(float *));
    int *bucketCounts = (int *)malloc(BUCKET_SIZE * sizeof(int));

    for (i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (float *)malloc(n * sizeof(float));
        bucketCounts[i] = 0;
    }

    // Distributing elements into buckets
    for (i = 0; i < n; i++) {
        int bucketIndex = (int)(arr[i] * BUCKET_SIZE);
        if (bucketIndex >= BUCKET_SIZE) bucketIndex = BUCKET_SIZE - 1; // Ensure it fits in the last bucket
        buckets[bucketIndex][bucketCounts[bucketIndex]++] = arr[i];
    }

    // Sort each bucket and concatenate
    int index = 0;
    for (i = 0; i < BUCKET_SIZE; i++) {
        // If bucket is not empty, sort it
        if (bucketCounts[i] > 0) {
            // Simple insertion sort for individual bucket
            for (j = 1; j < bucketCounts[i]; j++) {
                float key = buckets[i][j];
                int k = j - 1;
                while (k >= 0 && buckets[i][k] > key) {
                    buckets[i][k + 1] = buckets[i][k];
                    k--;
                }
                buckets[i][k + 1] = key;
            }
            // Store back sorted bucket to the original array
            for (j = 0; j < bucketCounts[i]; j++) {
                arr[index++] = buckets[i][j];
            }
        }
    }

    // Free allocated memory
    for (i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketCounts);
}

// Function to print an array
void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%f ", arr[i]);
    }
    printf("\n");
}

// Main function demonstrating bucket sort with sample data
int main() {
    float arr[] = {0.897, 0.565, 0.656, 0.123, 0.665, 0.343, 0.456, 0.789, 0.214, 0.903};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: \n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array: \n");
    printArray(arr, n);

    return 0;
}