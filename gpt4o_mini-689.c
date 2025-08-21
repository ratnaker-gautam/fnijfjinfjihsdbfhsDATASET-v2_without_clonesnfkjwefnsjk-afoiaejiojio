//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_VALUE 1000
#define BUCKET_COUNT 10

// Structure to represent a Bucket
typedef struct Bucket {
    int *arr;
    int size;
    int capacity;
} Bucket;

// Function to initialize a bucket
Bucket* createBucket() {
    Bucket* bucket = (Bucket *)malloc(sizeof(Bucket));
    bucket->capacity = 10;  // Initial capacity
    bucket->size = 0;
    bucket->arr = (int *)malloc(bucket->capacity * sizeof(int));
    return bucket;
}

// Function to insert an element into a bucket
void insertBucket(Bucket *bucket, int value) {
    if (bucket->size == bucket->capacity) {
        bucket->capacity *= 2;
        bucket->arr = (int *)realloc(bucket->arr, bucket->capacity * sizeof(int));
    }
    bucket->arr[bucket->size++] = value;
}

// Function to sort a bucket using insertion sort
void bucketSort(Bucket *bucket) {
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

// Main bucket sort function
void bucketSortArray(int *input, int n) {
    if (n <= 0) return;

    // Step 1: Create buckets
    Bucket **buckets = (Bucket **)malloc(BUCKET_COUNT * sizeof(Bucket *));
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = createBucket();
    }

    // Step 2: Distribute input array elements into buckets
    for (int i = 0; i < n; i++) {
        int index = (input[i] * BUCKET_COUNT) / (MAX_VALUE + 1);
        insertBucket(buckets[index], input[i]);
    }

    // Step 3: Sort individual buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        bucketSort(buckets[i]);
    }

    // Step 4: Concatenate sorted buckets back into input array
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < buckets[i]->size; j++) {
            input[index++] = buckets[i]->arr[j];
        }
        free(buckets[i]->arr);
        free(buckets[i]);
    }
    
    free(buckets);
}

// Utility function to print an array
void printArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to execute the program
int main() {
    int data[] = {88, 12, 23, 45, 67, 70, 99, 21, 31, 53, 4, 5, 8, 19, 100, 0};
    int n = sizeof(data) / sizeof(data[0]);

    printf("Original Array:\n");
    printArray(data, n);

    bucketSortArray(data, n);

    printf("Sorted Array:\n");
    printArray(data, n);

    return 0;
}