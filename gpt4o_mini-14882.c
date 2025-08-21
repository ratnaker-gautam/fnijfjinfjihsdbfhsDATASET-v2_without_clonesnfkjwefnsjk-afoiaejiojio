//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

void bucketSort(float arr[], int n);
void printArray(float arr[], int size);

int main() {
    // Here we define the array we want to sort
    float arr[] = {0.42, 0.32, 0.23, 0.49, 0.37, 0.67, 0.78, 
                   0.18, 0.26, 0.40};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original array: \n");
    printArray(arr, n);
    
    bucketSort(arr, n);
    
    printf("Sorted array: \n");
    printArray(arr, n);
    
    return 0;
}

// Function to perform bucket sort
void bucketSort(float arr[], int n) {
    if (n <= 0) return;

    // Create an array of empty buckets
    int bucketCount = 10;
    float** buckets = malloc(bucketCount * sizeof(float*));
    int* bucketSizes = malloc(bucketCount * sizeof(int));

    // Initialize buckets and sizes
    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = malloc(n * sizeof(float)); // Allocate memory for each bucket
        bucketSizes[i] = 0; // Initialize sizes of buckets
    }

    // Place elements in different buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(arr[i] * bucketCount); // Get the index of the bucket
        // Make sure to handle the minimal edge case
        if (bucketIndex >= bucketCount) bucketIndex = bucketCount - 1;
        buckets[bucketIndex][bucketSizes[bucketIndex]++] = arr[i]; // Add element to bucket
    }

    // Sort individual buckets and put them back into arr
    int idx = 0;
    for (int i = 0; i < bucketCount; i++) {
        if (bucketSizes[i] > 0) {
            // Sort the current bucket using insertion sort
            for (int j = 1; j < bucketSizes[i]; j++) {
                float key = buckets[i][j];
                int k = j - 1;
                while (k >= 0 && buckets[i][k] > key) {
                    buckets[i][k + 1] = buckets[i][k];
                    k = k - 1;
                }
                buckets[i][k + 1] = key; // Place key in its correct location
            }
            // Copy sorted bucket back to the original array
            for (int j = 0; j < bucketSizes[i]; j++) {
                arr[idx++] = buckets[i][j];
            }
        }
    }

    // Free allocated memory for buckets
    for (int i = 0; i < bucketCount; i++) {
        free(buckets[i]); // Free each bucket's memory
    }
    free(buckets); // Free the bucket array
    free(bucketSizes); // Free sizes array
}

// Helper function to print the array
void printArray(float arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}