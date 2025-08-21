//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 10

// Function to perform insertion sort on a bucket
void insertionSort(float arr[], int n) {
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(float array[], int n) {
    if (n <= 0) return;

    // Create buckets
    float **buckets = malloc(BUCKET_SIZE * sizeof(float *));
    int *bucketSizes = calloc(BUCKET_SIZE, sizeof(int));
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = malloc(n * sizeof(float)); // Allocate memory for each bucket
    }

    // Distribute elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(BUCKET_SIZE * array[i]); // Find the index of the bucket
        if (bucketIndex >= BUCKET_SIZE) {
            bucketIndex = BUCKET_SIZE - 1; // Ensure the index is within bounds
        }
        buckets[bucketIndex][bucketSizes[bucketIndex]] = array[i]; // Add to the appropriate bucket
        bucketSizes[bucketIndex]++;
    }

    // Sort each bucket and merge the results
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]); // Sort the bucket
            for (int j = 0; j < bucketSizes[i]; j++) {
                array[index++] = buckets[i][j]; // Merge the sorted bucket back into the array
            }
        }
    }

    // Free allocated memory
    for (int i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

// A utility function to print an array
void printArray(float array[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", array[i]);
    }
    printf("\n");
}

// Main function to execute the bucket sort
int main() {
    float data[] = {0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.45, 0.29, 0.73, 0.93, 0.85, 0.12, 0.69, 0.77};
    int n = sizeof(data) / sizeof(data[0]);
    
    printf("Original array:\n");
    printArray(data, n);

    bucketSort(data, n);

    printf("Sorted array:\n");
    printArray(data, n);

    return 0;
}