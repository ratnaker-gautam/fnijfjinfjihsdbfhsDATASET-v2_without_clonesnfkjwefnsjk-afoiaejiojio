//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10  // Define the number of buckets for sorting

// A structure to represent a bucket
typedef struct Bucket {
    float *array;     // Array to hold numbers
    int count;       // Count of numbers in the bucket
} Bucket;

// Function to create buckets
Bucket* createBuckets(int bucketCount) {
    Bucket *buckets = (Bucket*) malloc(sizeof(Bucket) * bucketCount);
    for(int i = 0; i < bucketCount; i++) {
        buckets[i].array = (float*) malloc(sizeof(float) * 100);  // Assuming max 100 items per bucket
        buckets[i].count = 0;  // Initialize count
    }
    return buckets;
}

// Function to sort an array using Bucket Sort
void bucketSort(float *array, int n) {
    if (n <= 0) return;  // Guard against empty array

    // Create the buckets
    Bucket *buckets = createBuckets(BUCKET_COUNT);
    
    // Find the maximum value in the array to determine the range
    float maxValue = array[0];
    for (int i = 1; i < n; i++) {
        if (array[i] > maxValue) {
            maxValue = array[i];
        }
    }

    // Distribute array elements into buckets
    for (int i = 0; i < n; i++) {
        int index = (int)(array[i] / maxValue * BUCKET_COUNT);
        if (index >= BUCKET_COUNT) index = BUCKET_COUNT - 1;  // Handle edge case
        buckets[index].array[buckets[index].count++] = array[i];  // Add to bucket
    }

    // Sort each bucket and collect results
    int k = 0;  // Index for the sorted array
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (buckets[i].count > 0) {
            // Sort each bucket using a simple sorting algorithm (e.g., insertion sort)
            for (int j = 1; j < buckets[i].count; j++) {
                float key = buckets[i].array[j];
                int l = j - 1;
                while (l >= 0 && buckets[i].array[l] > key) {
                    buckets[i].array[l + 1] = buckets[i].array[l];
                    l--;
                }
                buckets[i].array[l + 1] = key;
            }
            // Merge sorted bucket back into the original array
            for (int j = 0; j < buckets[i].count; j++) {
                array[k++] = buckets[i].array[j];
            }
        }
    }

    // Free allocated memory for buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i].array);
    }
    free(buckets);
}

// Function to print the array
void printArray(float *array, int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", array[i]);
    }
    printf("\n");
}

// Main function to execute the sorting
int main() {
    float array[] = {0.42, 0.32, 0.24, 0.42, 0.53, 0.48, 0.00, 0.99, 0.75, 0.61};
    int n = sizeof(array) / sizeof(array[0]);

    printf("Original array: \n");
    printArray(array, n);

    bucketSort(array, n);

    printf("Sorted array: \n");
    printArray(array, n);

    return 0;
}