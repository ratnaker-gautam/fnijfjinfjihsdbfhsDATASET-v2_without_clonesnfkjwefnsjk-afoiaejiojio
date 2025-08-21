//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BUCKETS 10
#define ARRAY_SIZE 100

// Structure to create buckets
typedef struct Bucket {
    float* values;
    int count;
} Bucket;

// Function to create a bucket
Bucket* createBucket() {
    Bucket* bucket = (Bucket*)malloc(sizeof(Bucket));
    bucket->values = (float*)malloc(ARRAY_SIZE * sizeof(float));
    bucket->count = 0;
    return bucket;
}

// Function to free bucket memory
void freeBucket(Bucket* bucket) {
    free(bucket->values);
    free(bucket);
}

// Function to perform Insertion Sort on a bucket
void insertionSort(float* arr, int n) {
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to implement Bucket Sort
void bucketSort(float* arr, int n) {
    // Create buckets
    Bucket** buckets = (Bucket**)malloc(NUM_BUCKETS * sizeof(Bucket*));
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i] = createBucket();
    }

    // Distribute the input values into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(NUM_BUCKETS * arr[i]);
        // Ensure the index is within bounds
        if (bucketIndex >= NUM_BUCKETS) {
            bucketIndex = NUM_BUCKETS - 1;
        }
        buckets[bucketIndex]->values[buckets[bucketIndex]->count++] = arr[i];
    }

    // Sort individual buckets
    for (int i = 0; i < NUM_BUCKETS; i++) {
        if (buckets[i]->count > 0) {
            insertionSort(buckets[i]->values, buckets[i]->count);
        }
    }

    // Concatenate the sorted buckets back into the original array
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < buckets[i]->count; j++) {
            arr[index++] = buckets[i]->values[j];
        }
        freeBucket(buckets[i]); // Free each bucket after use
    }

    free(buckets);
}

// Function to print the array
void printArray(float* arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

// Function to generate random float numbers
void generateRandomArray(float* arr, int n, float maxValue) {
    for (int i = 0; i < n; i++) {
        arr[i] = (float)rand() / RAND_MAX * maxValue;
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    float arr[ARRAY_SIZE];
    generateRandomArray(arr, ARRAY_SIZE, 1.0); // Generate random floats between 0 and 1

    printf("Unsorted Array:\n");
    printArray(arr, ARRAY_SIZE);

    bucketSort(arr, ARRAY_SIZE); // Sort using Bucket Sort

    printf("Sorted Array:\n");
    printArray(arr, ARRAY_SIZE);

    return 0;
}