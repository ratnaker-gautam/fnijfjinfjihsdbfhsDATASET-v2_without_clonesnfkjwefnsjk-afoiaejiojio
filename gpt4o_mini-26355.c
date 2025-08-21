//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

#define BUCKET_COUNT 10

// Function to create a bucket
typedef struct Bucket {
    int *arr;
    int size;
    int capacity;
} Bucket;

// Function to create a bucket
Bucket* createBucket() {
    Bucket *bucket = (Bucket*)malloc(sizeof(Bucket));
    bucket->capacity = 10; // Initial capacity
    bucket->size = 0;
    bucket->arr = (int*)malloc(bucket->capacity * sizeof(int));
    if (bucket->arr == NULL) {
        fprintf(stderr, "Memory allocation failed for bucket array.\n");
        exit(EXIT_FAILURE);
    }
    return bucket;
}

// Function to insert an element into a bucket
void insertIntoBucket(Bucket *bucket, int value) {
    if (bucket->size == bucket->capacity) {
        bucket->capacity *= 2;
        bucket->arr = (int*)realloc(bucket->arr, bucket->capacity * sizeof(int));
        if (bucket->arr == NULL) {
            fprintf(stderr, "Memory reallocation failed for bucket array.\n");
            exit(EXIT_FAILURE);
        }
    }
    bucket->arr[bucket->size] = value;
    bucket->size++;
}

// Function to sort a bucket using insertion sort
void sortBucket(Bucket *bucket) {
    for (int i = 1; i < bucket->size; i++) {
        int key = bucket->arr[i];
        int j = i - 1;
        while (j >= 0 && bucket->arr[j] > key) {
            bucket->arr[j + 1] = bucket->arr[j];
            j--;
        }
        bucket->arr[j + 1] = key;
    }
}

// The actual bucket sort implementation
void bucketSort(int *arr, int n) {
    if (n <= 0) {
        fprintf(stderr, "Array size should be greater than zero.\n");
        exit(EXIT_FAILURE);
    }

    // Step 1: Create buckets and initialize them
    Bucket **buckets = (Bucket**)malloc(BUCKET_COUNT * sizeof(Bucket*));
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = createBucket();
    }

    // Step 2: Assign elements into buckets
    for (int i = 0; i < n; i++) {
        int index = (arr[i] * BUCKET_COUNT) / (INT_MAX + 1);
        if (index >= BUCKET_COUNT) {
            index = BUCKET_COUNT - 1;  // Place in last bucket if out of range
        }
        insertIntoBucket(buckets[index], arr[i]);
    }

    // Step 3: Sort each bucket and collect results
    int currentIndex = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        sortBucket(buckets[i]);
        for (int j = 0; j < buckets[i]->size; j++) {
            arr[currentIndex++] = buckets[i]->arr[j];
        }
        // Clean up the bucket's resources
        free(buckets[i]->arr);
        free(buckets[i]);
    }
    free(buckets);
}

// Main method to test the bucket sort implementation
int main() {
    int arr[] = {42, 32, 53, 12, 93, 22, 15, 64, 57, 81};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Print the original array
    printf("Original Array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Perform bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    printf("Sorted Array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}