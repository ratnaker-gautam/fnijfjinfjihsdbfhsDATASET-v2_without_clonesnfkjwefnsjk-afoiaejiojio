//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKET_COUNT 10
#define MAX_VALUE 100.0

// Structure to represent a Bucket
typedef struct {
    float *array;
    int size;
    int capacity;
} Bucket;

// Function prototypes
Bucket* createBucket(int capacity);
void addToBucket(Bucket *bucket, float value);
void sortBucket(Bucket *bucket);
void freeBucket(Bucket *bucket);
void bucketSort(float *array, int n);
void printArray(const float *array, int n);
void pirateTreasureHunt(float *array, int n);

// Main Program
int main() {
    // Array to sort
    float treasures[] = { 29.5, 10.4, 76.3, 23.2, 15.8, 34.6, 65.4, 6.8, 88.1, 91.0 };
    int n = sizeof(treasures) / sizeof(treasures[0]);

    printf("Ahoy mates! Let's embark on a pirate treasure hunt...\n");
    printf("Unsorted Treasures (Float Values): \n");
    printArray(treasures, n);
    
    // Sorting the treasures (array)
    bucketSort(treasures, n);
    
    printf("Sorted Treasures (Float Values): \n");
    printArray(treasures, n);
    
    return 0;
}

// Creates a new bucket
Bucket* createBucket(int capacity) {
    Bucket *bucket = (Bucket*)malloc(sizeof(Bucket));
    bucket->array = (float*)malloc(sizeof(float) * capacity);
    bucket->size = 0;
    bucket->capacity = capacity;
    return bucket;
}

// Adds an element to the bucket
void addToBucket(Bucket *bucket, float value) {
    if (bucket->size < bucket->capacity) {
        bucket->array[bucket->size++] = value;
    }
}

// Simple insertion sort for a bucket
void sortBucket(Bucket *bucket) {
    for (int i = 1; i < bucket->size; i++) {
        float key = bucket->array[i];
        int j = i - 1;
        while (j >= 0 && bucket->array[j] > key) {
            bucket->array[j + 1] = bucket->array[j];
            j--;
        }
        bucket->array[j + 1] = key;
    }
}

// Free allocated memory for the bucket
void freeBucket(Bucket *bucket) {
    free(bucket->array);
    free(bucket);
}

// Bucket Sort function
void bucketSort(float *array, int n) {
    Bucket **buckets = (Bucket**)malloc(sizeof(Bucket*) * BUCKET_COUNT);
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = createBucket(n);
    }

    // Place elements into buckets
    for (int i = 0; i < n; i++) {
        int index = (int)(array[i] / (MAX_VALUE / BUCKET_COUNT));
        addToBucket(buckets[index], array[i]);
    }

    // Sort each bucket and concatenate
    int idx = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        sortBucket(buckets[i]);
        for (int j = 0; j < buckets[i]->size; j++) {
            array[idx++] = buckets[i]->array[j];
        }
        freeBucket(buckets[i]);
    }

    free(buckets);
}

// Function to print the array
void printArray(const float *array, int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", array[i]);
    }
    printf("\n");
}

// Pirate-themed treasure hunting function
void pirateTreasureHunt(float *array, int n) {
    // Just for theme context; the actual sorting is done in bucketSort function
    printf("Searching for treasure...\n");
    for (int i = 0; i < n; i++) {
        printf("Found treasure worth %.2f doubloons!\n", array[i]);
    }
}