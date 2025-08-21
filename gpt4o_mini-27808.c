//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define BUCKET_COUNT 10

typedef struct Bucket {
    float* values;
    int count;
} Bucket;

// Function to create and initialize buckets
Bucket* createBuckets(int bucketCount) {
    Bucket* buckets = (Bucket*)malloc(bucketCount * sizeof(Bucket));
    for (int i = 0; i < bucketCount; i++) {
        buckets[i].values = (float*)malloc(SIZE * sizeof(float));
        buckets[i].count = 0;
    }
    return buckets;
}

// Function to distribute elements into buckets
void distributeToBuckets(float* arr, int size, Bucket* buckets) {
    for (int i = 0; i < size; i++) {
        int bucketIndex = (int)(arr[i] * BUCKET_COUNT);
        if (bucketIndex >= BUCKET_COUNT) {
            bucketIndex = BUCKET_COUNT - 1; // Ensure index is within bounds
        }
        buckets[bucketIndex].values[buckets[bucketIndex].count++] = arr[i];
    }
}

// Simple insertion sort for sorting individual buckets
void insertionSort(float* values, int count) {
    for (int i = 1; i < count; i++) {
        float key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(float* arr, int size) {
    Bucket* buckets = createBuckets(BUCKET_COUNT);
    
    distributeToBuckets(arr, size, buckets);

    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        insertionSort(buckets[i].values, buckets[i].count);
        for (int j = 0; j < buckets[i].count; j++) {
            arr[index++] = buckets[i].values[j];
        }
    }

    for (int i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i].values);
    }
    free(buckets);
}

// Function to generate random float numbers
void generateRandomFloats(float* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = (float)rand() / RAND_MAX; // Values between 0.0 and 1.0
    }
}

// Function to print an array
void printArray(float* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%f ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed for randomness
    float arr[SIZE];

    generateRandomFloats(arr, SIZE);
    printf("Unsorted array:\n");
    printArray(arr, SIZE);

    bucketSort(arr, SIZE);
    printf("Sorted array:\n");
    printArray(arr, SIZE);

    return 0;
}