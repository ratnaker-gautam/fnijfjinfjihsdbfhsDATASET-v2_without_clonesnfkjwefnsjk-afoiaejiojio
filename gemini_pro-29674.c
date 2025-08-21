//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a bucket
typedef struct Bucket {
    int *array;
    int size;
    int capacity;
} Bucket;

// Create a new bucket with a specified capacity
Bucket *createBucket(int capacity) {
    Bucket *bucket = (Bucket *)malloc(sizeof(Bucket));
    bucket->array = (int *)malloc(capacity * sizeof(int));
    bucket->size = 0;
    bucket->capacity = capacity;
    return bucket;
}

// Insert an element into a bucket
void insertIntoBucket(Bucket *bucket, int element) {
    if (bucket->size == bucket->capacity) {
        bucket->capacity *= 2;
        bucket->array = (int *)realloc(bucket->array, bucket->capacity * sizeof(int));
    }
    bucket->array[bucket->size++] = element;
}

// Sort the elements in a bucket using the insertion sort algorithm
void sortBucket(Bucket *bucket) {
    for (int i = 1; i < bucket->size; i++) {
        int key = bucket->array[i];
        int j = i - 1;
        while (j >= 0 && bucket->array[j] > key) {
            bucket->array[j + 1] = bucket->array[j];
            j--;
        }
        bucket->array[j + 1] = key;
    }
}

// Perform bucket sort on an array of integers
void bucketSort(int *array, int size) {
    // Create an array of buckets
    Bucket **buckets = (Bucket **)malloc(size * sizeof(Bucket *));

    // Initialize all buckets
    for (int i = 0; i < size; i++) {
        buckets[i] = createBucket(size);
    }

    // Distribute the elements into the buckets
    for (int i = 0; i < size; i++) {
        insertIntoBucket(buckets[array[i]], array[i]);
    }

    // Sort the elements in each bucket
    for (int i = 0; i < size; i++) {
        sortBucket(buckets[i]);
    }

    // Concatenate the sorted elements from the buckets into the original array
    int index = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < buckets[i]->size; j++) {
            array[index++] = buckets[i]->array[j];
        }
    }

    // Free the allocated memory
    for (int i = 0; i < size; i++) {
        free(buckets[i]->array);
        free(buckets[i]);
    }
    free(buckets);
}

// Print an array of integers
void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    // Test the bucket sort algorithm
    int array[] = {5, 3, 1, 7, 4, 2, 6};
    int size = sizeof(array) / sizeof(array[0]);

    printf("Original array:\n");
    printArray(array, size);

    bucketSort(array, size);

    printf("Sorted array:\n");
    printArray(array, size);

    return 0;
}