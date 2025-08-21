//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10

// Function to perform insertion sort on an array
void insertionSort(float* arr, int size) {
    for (int i = 1; i < size; i++) {
        float key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to perform the bucket sort
void bucketSort(float* arr, int n) {
    // Create an array of buckets
    float** buckets = (float**)malloc(BUCKET_COUNT * sizeof(float*));
    int* bucketSizes = (int*)malloc(BUCKET_COUNT * sizeof(int));

    // Initialize the buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = (float*)malloc(n * sizeof(float));  // Maximum size as n
        bucketSizes[i] = 0;
    }

    // Distribute the input into buckets based on their value
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(arr[i] * BUCKET_COUNT);
        if (bucketIndex >= BUCKET_COUNT) {
            bucketIndex = BUCKET_COUNT - 1;
        }
        buckets[bucketIndex][bucketSizes[bucketIndex]] = arr[i];
        bucketSizes[bucketIndex]++;
    }

    // Sort each bucket and concatenate results
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]);
            for (int j = 0; j < bucketSizes[i]; j++) {
                arr[index++] = buckets[i][j];
            }
        }
    }

    // Clean up memory
    for (int i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

// Function to print an array
void printArray(float* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%f ", arr[i]);
    }
    printf("\n");
}

// Main function to demonstrate bucket sort
int main() {
    // Sample array of floating point numbers
    float arr[] = {0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.60, 0.94, 0.05};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}