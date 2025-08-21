//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 10 // Define the number of buckets

// Function to perform bucket sort
void bucketSort(float arr[], int n) {
    // Create an array of buckets
    float **buckets = (float **)malloc(BUCKET_SIZE * sizeof(float *));
    int *bucketCount = (int *)malloc(BUCKET_SIZE * sizeof(int));

    // Initialize buckets
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (float *)malloc(n * sizeof(float));
        bucketCount[i] = 0;
    }

    // Distribute input array elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int) (BUCKET_SIZE * arr[i]); // Determine the bucket index
        if (bucketIndex >= BUCKET_SIZE) {
            bucketIndex = BUCKET_SIZE - 1; // Handle edge case for max values
        }
        buckets[bucketIndex][bucketCount[bucketIndex]] = arr[i];
        bucketCount[bucketIndex]++;
    }

    // Sort each bucket and gather the results
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        // Sort the individual buckets
        if (bucketCount[i] > 0) {
            // Simple insertion sort for the individual bucket
            for (int j = 1; j < bucketCount[i]; j++) {
                float key = buckets[i][j];
                int k = j - 1;
                while (k >= 0 && buckets[i][k] > key) {
                    buckets[i][k + 1] = buckets[i][k];
                    k--;
                }
                buckets[i][k + 1] = key;
            }
            
            // Store sorted buckets back to the original array
            for (int j = 0; j < bucketCount[i]; j++) {
                arr[index++] = buckets[i][j];
            }
        }
    }

    // Free allocated memory
    for (int i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketCount);
}

// Function to print the array
void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%f ", arr[i]);
    }
    printf("\n");
}

// Main function to execute the program
int main() {
    // Example dataset
    float arr[] = {0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.48};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: \n");
    printArray(arr, n);

    // Perform bucket sort
    bucketSort(arr, n);

    printf("Sorted array: \n");
    printArray(arr, n);

    return 0;
}