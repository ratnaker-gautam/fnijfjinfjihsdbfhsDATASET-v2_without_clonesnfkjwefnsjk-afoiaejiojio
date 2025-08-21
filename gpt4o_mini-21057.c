//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BUCKET_COUNT 10

// Function to sort individual buckets using insertion sort
void insertionSort(int *bucket, int size) {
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

// Function to perform bucket sort
void bucketSort(int *array, int n) {
    // Step 1: Create buckets
    int **buckets = malloc(BUCKET_COUNT * sizeof(int *));
    int *bucketSizes = calloc(BUCKET_COUNT, sizeof(int));

    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = malloc(n * sizeof(int)); // Allocate max size for simplicity
    }

    // Step 2: Distribute elements into buckets
    for (int i = 0; i < n; i++) {
        int index = array[i] * BUCKET_COUNT / (n + 1); // Mapping to a bucket
        if (index >= BUCKET_COUNT) {
            index = BUCKET_COUNT - 1; // To handle the last bucket
        }
        buckets[index][bucketSizes[index]++] = array[i];
    }

    // Step 3: Sort individual buckets and concatenate
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]);
            for (int j = 0; j < bucketSizes[i]; j++) {
                array[index++] = buckets[i][j];
            }
        }
    }

    // Step 4: Clean up memory
    for (int i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

// Utility function to print an array
void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Main function
int main() {
    // Example array to be sorted
    int array[] = {4, 2, 9, 7, 5, 1, 3, 8, 6, 0};
    int n = sizeof(array) / sizeof(array[0]);

    printf("Original Array:\n");
    printArray(array, n);

    // Perform bucket sort
    bucketSort(array, n);

    printf("Sorted Array:\n");
    printArray(array, n);

    return 0;
}