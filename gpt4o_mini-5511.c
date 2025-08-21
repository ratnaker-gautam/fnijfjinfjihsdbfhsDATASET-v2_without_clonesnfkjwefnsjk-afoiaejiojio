//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 10  // Size of each bucket

// Function to perform insertion sort on a single bucket
void insertionSort(float *bucket, int size) {
    for (int i = 1; i < size; i++) {
        float key = bucket[i];
        int j = i - 1;
        while (j >= 0 && bucket[j] > key) {
            bucket[j + 1] = bucket[j];
            j--;
        }
        bucket[j + 1] = key;
    }
}

// Function to perform the bucket sort
void bucketSort(float *arr, int n) {
    if (n <= 0) return;

    // Create an array of buckets
    int numBuckets = (int)(n / BUCKET_SIZE) + 1;
    float **buckets = (float **)malloc(numBuckets * sizeof(float *));
    int *bucketSizes = (int *)malloc(numBuckets * sizeof(int));
    
    for (int i = 0; i < numBuckets; i++) {
        buckets[i] = (float *)malloc(BUCKET_SIZE * sizeof(float));
        bucketSizes[i] = 0;
    }

    // Distribute the input array elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(arr[i] * numBuckets);  // Determine the bucket index
        if (bucketIndex >= numBuckets) bucketIndex = numBuckets - 1; // Handle edge case
        buckets[bucketIndex][bucketSizes[bucketIndex]++] = arr[i];
    }

    // Sort individual buckets and gather results
    int index = 0;
    for (int i = 0; i < numBuckets; i++) {
        // Sort each bucket
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]);
            // Gather the sorted elements back into the original array
            for (int j = 0; j < bucketSizes[i]; j++) {
                arr[index++] = buckets[i][j];
            }
        }
    }

    // Free memory allocated for buckets
    for (int i = 0; i < numBuckets; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

// Function to print the array
void printArray(float *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

// Main function
int main() {
    float arr[] = {0.42, 0.32, 0.33, 0.52, 0.37, 0.51, 0.33, 0.95, 0.78, 0.98};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: \n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array: \n");
    printArray(arr, n);

    return 0;
}