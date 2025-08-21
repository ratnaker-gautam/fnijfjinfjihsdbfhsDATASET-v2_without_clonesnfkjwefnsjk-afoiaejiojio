//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKET_COUNT 10

void bucketSort(float arr[], int n) {
    // Create an array of buckets
    float** buckets = (float**) malloc(BUCKET_COUNT * sizeof(float*));
    int* bucketSizes = (int*) malloc(BUCKET_COUNT * sizeof(int));

    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = (float*) malloc(n * sizeof(float));
        bucketSizes[i] = 0; // Initialize bucket size
    }

    // Scatter the input array elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(arr[i] * BUCKET_COUNT);
        if (bucketIndex >= BUCKET_COUNT) {
            bucketIndex = BUCKET_COUNT - 1; // Handle edge case
        }
        buckets[bucketIndex][bucketSizes[bucketIndex]++] = arr[i]; // Place element in bucket
    }

    // Sort each bucket and gather the results
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (bucketSizes[i] > 0) {
            // Sort current bucket using insertion sort
            for (int j = 1; j < bucketSizes[i]; j++) {
                float temp = buckets[i][j];
                int k = j - 1;

                while (k >= 0 && buckets[i][k] > temp) {
                    buckets[i][k + 1] = buckets[i][k];
                    k--;
                }
                buckets[i][k + 1] = temp;
            }
        }

        // Gather sorted elements into original array
        for (int j = 0; j < bucketSizes[i]; j++) {
            arr[index++] = buckets[i][j];
        }
    }

    // Free allocated memory for buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.3f ", arr[i]);
    }
    printf("\n");
}

int main() {
    // Format and present the main program
    printf("Welcome to the Peaceful Bucket Sort Program\n");
    printf("---------------------------------------------------\n");

    // Sample array to be sorted
    float arr[] = {0.9, 0.1, 0.5, 0.8, 0.2, 0.3, 0.4, 0.7, 0.6, 0.0};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    printf("Thank you for using the Peaceful Bucket Sort Program!\n");
    return 0;
}