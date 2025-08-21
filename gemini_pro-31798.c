//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of elements in the input array
#define MAX_SIZE 10000

// Define the maximum number of buckets
#define MAX_BUCKETS 10

// Define the data structure for a bucket
typedef struct Bucket {
    int *elements;
    int size;
    int capacity;
} Bucket;

// Create a new bucket
Bucket *createBucket(int capacity) {
    Bucket *bucket = (Bucket *)malloc(sizeof(Bucket));
    bucket->elements = (int *)malloc(sizeof(int) * capacity);
    bucket->size = 0;
    bucket->capacity = capacity;
    return bucket;
}

// Insert an element into a bucket
void insertIntoBucket(Bucket *bucket, int element) {
    if (bucket->size == bucket->capacity) {
        // Double the capacity of the bucket
        bucket->elements = (int *)realloc(bucket->elements, sizeof(int) * bucket->capacity * 2);
        bucket->capacity *= 2;
    }
    bucket->elements[bucket->size++] = element;
}

// Sort the elements in a bucket
void sortBucket(Bucket *bucket) {
    for (int i = 0; i < bucket->size - 1; i++) {
        for (int j = i + 1; j < bucket->size; j++) {
            if (bucket->elements[i] > bucket->elements[j]) {
                int temp = bucket->elements[i];
                bucket->elements[i] = bucket->elements[j];
                bucket->elements[j] = temp;
            }
        }
    }
}

// Perform bucket sort on the input array
void bucketSort(int *input, int size) {
    // Create an array of buckets
    Bucket *buckets[MAX_BUCKETS];
    for (int i = 0; i < MAX_BUCKETS; i++) {
        buckets[i] = createBucket(MAX_SIZE / MAX_BUCKETS);
    }

    // Distribute the elements into the buckets
    for (int i = 0; i < size; i++) {
        int bucketIndex = input[i] / MAX_SIZE * MAX_BUCKETS;
        insertIntoBucket(buckets[bucketIndex], input[i]);
    }

    // Sort the elements in each bucket
    for (int i = 0; i < MAX_BUCKETS; i++) {
        sortBucket(buckets[i]);
    }

    // Concatenate the sorted elements from the buckets
    int index = 0;
    for (int i = 0; i < MAX_BUCKETS; i++) {
        for (int j = 0; j < buckets[i]->size; j++) {
            input[index++] = buckets[i]->elements[j];
        }
    }
}

// Print the elements in the input array
void printArray(int *input, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", input[i]);
    }
    printf("\n");
}

int main() {
    // Generate a random input array
    int input[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        input[i] = rand() % MAX_SIZE;
    }

    // Print the unsorted input array
    printf("Unsorted array:\n");
    printArray(input, MAX_SIZE);

    // Sort the input array using bucket sort
    bucketSort(input, MAX_SIZE);

    // Print the sorted input array
    printf("Sorted array:\n");
    printArray(input, MAX_SIZE);

    return 0;
}