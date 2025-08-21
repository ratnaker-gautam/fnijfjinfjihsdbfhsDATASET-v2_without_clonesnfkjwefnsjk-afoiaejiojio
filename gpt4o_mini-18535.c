//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100
#define BUCKET_COUNT 10  // Adjust based on the maximum value range

// Structure to hold bucket data
typedef struct Bucket {
    int *arr;
    int size;
} Bucket;

// Function to initialize a bucket
Bucket createBucket() {
    Bucket bucket;
    bucket.arr = (int *)malloc(sizeof(int) * MAX_STRING_LENGTH);
    bucket.size = 0;
    return bucket;
}

// Function to add elements to the bucket
void addToBucket(Bucket *bucket, int value) {
    bucket->arr[bucket->size++] = value;
}

// Function to sort individual buckets
void bucketSort(Bucket *bucket) {
    for (int i = 0; i < bucket->size - 1; i++) {
        for (int j = 0; j < bucket->size - i - 1; j++) {
            if (bucket->arr[j] > bucket->arr[j + 1]) {
                // Swap
                int temp = bucket->arr[j];
                bucket->arr[j] = bucket->arr[j + 1];
                bucket->arr[j + 1] = temp;
            }
        }
    }
}

// Function to perform bucket sort
void bucketSortArray(int *arr, int length) {
    Bucket buckets[BUCKET_COUNT];

    // Initialize buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = createBucket();
    }

    // Distribute input array elements into buckets
    for (int i = 0; i < length; i++) {
        int index = (arr[i] * BUCKET_COUNT) / 100; // Adjusting index range based on data
        if (index >= BUCKET_COUNT) {
            index = BUCKET_COUNT - 1;
        }
        addToBucket(&buckets[index], arr[i]);
    }

    // Sort individual buckets and gather the results
    int k = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        bucketSort(&buckets[i]);
        for (int j = 0; j < buckets[i].size; j++) {
            arr[k++] = buckets[i].arr[j];
        }
        free(buckets[i].arr); // Freeing memory for each bucket
    }
}

// Function to print an array
void printArray(int *arr, int length) {
    for (int i = 0; i < length; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to demonstrate the bucket sort
int main() {
    int numbers[] = {42, 32, 33, 52, 37, 47, 51, 61, 21, 1};
    int length = sizeof(numbers) / sizeof(numbers[0]);

    printf("Unsorted array: \n");
    printArray(numbers, length);
    
    bucketSortArray(numbers, length);
    
    printf("Sorted array: \n");
    printArray(numbers, length);

    return 0;
}