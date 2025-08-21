//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define BUCKET_COUNT 10

// Structure to represent a bucket
typedef struct Bucket {
    float* items;
    int size;
    int capacity;
} Bucket;

// Function to initialize a bucket
void initBucket(Bucket* bucket, int capacity) {
    bucket->items = (float*)malloc(sizeof(float) * capacity);
    bucket->size = 0;
    bucket->capacity = capacity;
}

// Function to add an item to a bucket
void addItemToBucket(Bucket* bucket, float item) {
    if (bucket->size >= bucket->capacity) {
        bucket->capacity *= 2;
        bucket->items = (float*)realloc(bucket->items, sizeof(float) * bucket->capacity);
    }
    bucket->items[bucket->size++] = item;
}

// Function to sort a bucket using insertion sort
void sortBucket(Bucket* bucket) {
    for (int i = 1; i < bucket->size; i++) {
        float key = bucket->items[i];
        int j = i - 1;

        while (j >= 0 && bucket->items[j] > key) {
            bucket->items[j + 1] = bucket->items[j];
            j--;
        }
        bucket->items[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(float* arr, int n) {
    Bucket buckets[BUCKET_COUNT];
    for (int i = 0; i < BUCKET_COUNT; i++) {
        initBucket(&buckets[i], 5); // Each bucket starts with a capacity of 5
    }

    // Distribute the input array elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(BUCKET_COUNT * arr[i]); // Index based on value
        if (bucketIndex >= BUCKET_COUNT) {
            bucketIndex = BUCKET_COUNT - 1; // Handle max value case
        }
        addItemToBucket(&buckets[bucketIndex], arr[i]);
    }

    // Sort each bucket and gather the results
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        sortBucket(&buckets[i]);
        for (int j = 0; j < buckets[i].size; j++) {
            arr[index++] = buckets[i].items[j];
        }
        free(buckets[i].items); // Free allocated memory for the bucket
    }
}

// Function to generate random floating-point numbers
void generateRandomArray(float* arr, int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = ((float)rand() / RAND_MAX); // Generate numbers between 0.0 and 1.0
    }
}

// Function to print an array
void printArray(float* arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%f ", arr[i]);
    }
    printf("\n");
}

int main() {
    float arr[MAX_NUMBERS];

    // Generate random array
    generateRandomArray(arr, MAX_NUMBERS);
    printf("Unsorted array:\n");
    printArray(arr, MAX_NUMBERS);

    // Perform bucket sort
    bucketSort(arr, MAX_NUMBERS);
    printf("Sorted array:\n");
    printArray(arr, MAX_NUMBERS);

    return 0;
}