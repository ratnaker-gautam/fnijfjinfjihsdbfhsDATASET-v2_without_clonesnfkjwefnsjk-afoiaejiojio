//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKET_COUNT 10 // Defining the number of buckets
#define MAX_ELEMENTS_PER_BUCKET 100

// A structure to represent a bucket
typedef struct {
    int count;
    int elements[MAX_ELEMENTS_PER_BUCKET];
} Bucket;

// Function to initialize the buckets
void initializeBuckets(Bucket buckets[]) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i].count = 0;
    }
}

// Hash function to determine which bucket an element goes into
int getBucketIndex(int value) {
    return value / BUCKET_COUNT;
}

// Function to insert an element into the appropriate bucket
void insertIntoBucket(Bucket *bucket, int value) {
    if (bucket->count < MAX_ELEMENTS_PER_BUCKET) {
        bucket->elements[bucket->count] = value;
        bucket->count++;
    } else {
        printf("Bucket overflow! Could not insert value: %d\n", value);
    }
}

// Function to sort an individual bucket using insertion sort
void sortBucket(Bucket *bucket) {
    for (int i = 1; i < bucket->count; i++) {
        int key = bucket->elements[i];
        int j = i - 1;

        while (j >= 0 && bucket->elements[j] > key) {
            bucket->elements[j + 1] = bucket->elements[j];
            j--;
        }
        bucket->elements[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    Bucket buckets[BUCKET_COUNT];
    initializeBuckets(buckets);

    // Distributing the elements into the buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = getBucketIndex(arr[i]);
        if (bucketIndex >= 0 && bucketIndex < BUCKET_COUNT) {
            insertIntoBucket(&buckets[bucketIndex], arr[i]);
        } else {
            printf("Value %d is out of range!\n", arr[i]);
        }
    }

    // Sorting each bucket
    for (int i = 0; i < BUCKET_COUNT; i++) {
        sortBucket(&buckets[i]);
    }

    // Merging the sorted buckets back into the original array
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < buckets[i].count; j++) {
            arr[index++] = buckets[i].elements[j];
        }
    }
}

// Function to print the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to demonstrate bucket sort
int main() {
    // Let's have a little fun with random numbers in a defined range 
    int arr[] = {34, 23, 45, 32, 56, 22, 44, 1, 0, 75, 99, 100, 43, 57, 87, 21};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: \n");
    printArray(arr, n);

    // Now, let's buckle up for sorting
    bucketSort(arr, n);

    printf("Sorted array: \n");
    printArray(arr, n);

    return 0;
}