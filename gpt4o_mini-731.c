//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_VALUE 100
#define BUCKET_COUNT 10

// Helper function to initialize buckets
void initializeBuckets(int buckets[BUCKET_COUNT][MAX_VALUE], int bucketSizes[BUCKET_COUNT]) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        bucketSizes[i] = 0; // Start with an empty bucket
    }
}

// Function to find the right bucket for a given element
int getBucketIndex(int value) {
    return value * BUCKET_COUNT / (MAX_VALUE + 1);
}

// Function to perform insertion sort on a single bucket
void insertionSort(int bucket[], int size) {
    for (int i = 1; i < size; i++) {
        int key = bucket[i];
        int j = i - 1;

        while (j >= 0 && bucket[j] > key) {
            bucket[j + 1] = bucket[j];
            j--;
        }
        bucket[j + 1] = key;
    }
}

// Bucket sort function to sort the input array
void bucketSort(int array[], int size) {
    int buckets[BUCKET_COUNT][MAX_VALUE];
    int bucketSizes[BUCKET_COUNT];
    initializeBuckets(buckets, bucketSizes);

    // Distributing elements into buckets
    for (int i = 0; i < size; i++) {
        int bucketIndex = getBucketIndex(array[i]);
        buckets[bucketIndex][bucketSizes[bucketIndex]] = array[i];
        bucketSizes[bucketIndex]++;
    }

    // Sorting individual buckets and collecting the results
    int sortedIndex = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        // Sort each non-empty bucket
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]);

            // Copy sorted bucket back into the array
            for (int j = 0; j < bucketSizes[i]; j++) {
                array[sortedIndex++] = buckets[i][j];
            }
        }
    }
}

// Function to print the array
void printArray(int array[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Main function to demonstrate bucket sort
int main() {
    int data[] = {42, 32, 17, 93, 29, 57, 61, 89, 38, 51};
    int dataSize = sizeof(data) / sizeof(data[0]);

    printf("Original array:\n");
    printArray(data, dataSize);

    bucketSort(data, dataSize);

    printf("Sorted array:\n");
    printArray(data, dataSize);

    return 0;
}