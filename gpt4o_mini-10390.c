//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUCKET_SIZE 10  // Number of buckets
#define MAX_NUM 100.0  // Maximum possible number
#define NUM_ELEMENTS 50  // Number of elements to sort

typedef struct Bucket {
    float *numbers;
    int count;
} Bucket;

// Function prototypes
void bucketSort(float arr[], int n);
void insertIntoBucket(Bucket *bucket, float value);
void sortBucket(Bucket *bucket);
void printArray(float arr[], int n);
void freeBuckets(Bucket *buckets);

int main() {
    srand(time(NULL));  // Seed for random number generation

    // Generate random floating-point numbers
    float arr[NUM_ELEMENTS];
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        arr[i] = (float)(rand() % (int)MAX_NUM) + (float)(rand() % 100) / 100.0;  // Random float between 0 and 100
    }

    printf("Original array:\n");
    printArray(arr, NUM_ELEMENTS);

    bucketSort(arr, NUM_ELEMENTS);

    printf("\nSorted array:\n");
    printArray(arr, NUM_ELEMENTS);

    return 0;
}

void bucketSort(float arr[], int n) {
    if (n <= 0) return;

    // Create buckets
    Bucket buckets[BUCKET_SIZE];
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i].numbers = (float *)malloc(sizeof(float) * NUM_ELEMENTS);
        buckets[i].count = 0;
    }

    // Distribute input array elements into buckets
    for (int i = 0; i < n; i++) {
        int index = (int)(arr[i] / (MAX_NUM / BUCKET_SIZE));
        if (index >= BUCKET_SIZE) index = BUCKET_SIZE - 1;  // Handle edge case
        insertIntoBucket(&buckets[index], arr[i]);
    }

    // Sort individual buckets and collect the results
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        sortBucket(&buckets[i]);
        for (int j = 0; j < buckets[i].count; j++) {
            arr[index++] = buckets[i].numbers[j];
        }
    }

    // Free allocated memory
    freeBuckets(buckets);
}

void insertIntoBucket(Bucket *bucket, float value) {
    bucket->numbers[bucket->count++] = value;
}

void sortBucket(Bucket *bucket) {
    // Simple insertion sort for the individual bucket
    for (int i = 1; i < bucket->count; i++) {
        float key = bucket->numbers[i];
        int j = i - 1;
        while (j >= 0 && bucket->numbers[j] > key) {
            bucket->numbers[j + 1] = bucket->numbers[j];
            j--;
        }
        bucket->numbers[j + 1] = key;
    }
}

void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

void freeBuckets(Bucket *buckets) {
    for (int i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i].numbers);
    }
}