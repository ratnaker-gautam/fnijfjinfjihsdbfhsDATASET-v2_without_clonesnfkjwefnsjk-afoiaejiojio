//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10 // Define the number of buckets
#define MAX_NUM 100.0 // Define the maximum expected number

// Structure for each bucket
typedef struct {
    float *values;
    int size;
    int capacity;
} Bucket;

// Function prototypes
void initBucket(Bucket *bucket);
void freeBucket(Bucket *bucket);
void insertValue(Bucket *bucket, float value);
void sortBucket(Bucket *bucket);
void bucketSort(float *arr, int n);
void printArray(float *arr, int n);

int main() {
    float arr[] = {0.78, 0.17, 0.39, 0.26, 0.72, 0.28, 0.32, 0.12, 0.88, 0.99, 0.63, 0.46};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("\nSorted array:\n");
    printArray(arr, n);

    return 0;
}

// Initialize a bucket
void initBucket(Bucket *bucket) {
    bucket->size = 0;
    bucket->capacity = 10; // Initial capacity for the bucket
    bucket->values = (float *)malloc(bucket->capacity * sizeof(float));
    if (!bucket->values) {
        fprintf(stderr, "Memory allocation failed for bucket values.\n");
        exit(EXIT_FAILURE);
    }
}

// Free the memory allocated for a bucket
void freeBucket(Bucket *bucket) {
    free(bucket->values);
}

// Insert a value into a bucket, resizing if necessary
void insertValue(Bucket *bucket, float value) {
    if (bucket->size == bucket->capacity) {
        bucket->capacity *= 2; // Double the capacity
        bucket->values = (float *)realloc(bucket->values, bucket->capacity * sizeof(float));
        if (!bucket->values) {
            fprintf(stderr, "Memory reallocation failed for bucket values.\n");
            exit(EXIT_FAILURE);
        }
    }
    bucket->values[bucket->size++] = value;
}

// Sort a bucket using insertion sort
void sortBucket(Bucket *bucket) {
    for (int i = 1; i < bucket->size; i++) {
        float key = bucket->values[i];
        int j = i - 1;

        while (j >= 0 && bucket->values[j] > key) {
            bucket->values[j + 1] = bucket->values[j];
            j--;
        }
        bucket->values[j + 1] = key;
    }
}

// Bucket sort implementation
void bucketSort(float *arr, int n) {
    Bucket buckets[BUCKET_COUNT];
    for (int i = 0; i < BUCKET_COUNT; i++) {
        initBucket(&buckets[i]);
    }

    // Distributing input array values into buckets
    for (int i = 0; i < n; i++) {
        int index = (int)(arr[i] * BUCKET_COUNT); // Find the appropriate bucket
        if (index >= BUCKET_COUNT) {
            index = BUCKET_COUNT - 1; // Ensure index is within bounds
        }
        insertValue(&buckets[index], arr[i]);
    }

    // Sort and merge the buckets
    int idx = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        sortBucket(&buckets[i]);
        for (int j = 0; j < buckets[i].size; j++) {
            arr[idx++] = buckets[i].values[j];
        }
        freeBucket(&buckets[i]); // Free bucket memory
    }
}

// Print the array
void printArray(float *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}