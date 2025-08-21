//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 10

// Function to perform insertion sort on an array
void insertionSort(float arr[], int n) {
    int i, j;
    float key;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Function to perform Bucket Sort on an array
void bucketSort(float arr[], int n) {
    // Create an array of buckets
    int i, j;
    int bucketCount = BUCKET_SIZE;
    float **buckets = malloc(bucketCount * sizeof(float *));
    int *bucketSizes = calloc(bucketCount, sizeof(int));

    // Initialize buckets
    for (i = 0; i < bucketCount; i++) {
        buckets[i] = malloc(n * sizeof(float));
    }

    // Distribute input array values into buckets
    for (i = 0; i < n; i++) {
        int index = (int)(arr[i] * bucketCount); // Determine bucket index
        if (index >= bucketCount) {
            index = bucketCount - 1; // Ensure we do not exceed
        }
        buckets[index][bucketSizes[index]++] = arr[i];
    }

    // Sort each bucket and collect the results
    int index = 0;
    for (i = 0; i < bucketCount; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]); // Sort the bucket
            for (j = 0; j < bucketSizes[i]; j++) {
                arr[index++] = buckets[i][j]; // Collect sorted values
            }
        }
    }

    // Free allocated memory
    for (i = 0; i < bucketCount; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

// Function to print an array
void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

// Main function to run the Bucket Sort
int main() {
    float arr[] = {0.42, 0.32, 0.95, 0.12, 0.55, 0.43, 0.73, 0.25, 0.85, 0.66};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}