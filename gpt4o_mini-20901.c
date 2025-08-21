//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKET_SIZE 10

// Structure to represent a single bucket
typedef struct Bucket {
    int *array;
    int count;
} Bucket;

// Function to initialize a bucket
Bucket createBucket() {
    Bucket bucket;
    bucket.array = (int *)malloc(BUCKET_SIZE * sizeof(int));
    bucket.count = 0;
    return bucket;
}

// Function to free a bucket
void freeBucket(Bucket *bucket) {
    free(bucket->array);
    bucket->array = NULL;
}

// Function to insert value into a bucket
void insertIntoBucket(Bucket *bucket, int value) {
    if (bucket->count < BUCKET_SIZE) {
        bucket->array[bucket->count] = value;
        bucket->count++;
    } else {
        printf("Bucket overflow\n");
    }
}

// Function to perform insertion sort on a bucket
void bucketSortInsertion(Bucket *bucket) {
    int i, j, key;
    for (i = 1; i < bucket->count; i++) {
        key = bucket->array[i];
        j = i - 1;
        while (j >= 0 && bucket->array[j] > key) {
            bucket->array[j + 1] = bucket->array[j];
            j--;
        }
        bucket->array[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(int *array, int n) {
    int i, j;
    Bucket *buckets = (Bucket *)malloc(BUCKET_SIZE * sizeof(Bucket));
    
    // Initialize each bucket
    for (i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = createBucket();
    }

    // Distribute input array elements into buckets
    for (i = 0; i < n; i++) {
        int index = array[i] / BUCKET_SIZE;
        insertIntoBucket(&buckets[index], array[i]);
    }

    // Sort each bucket and store sorted elements back to the original array
    int index = 0;
    for (i = 0; i < BUCKET_SIZE; i++) {
        bucketSortInsertion(&buckets[i]);
        for (j = 0; j < buckets[i].count; j++) {
            array[index++] = buckets[i].array[j];
        }
        freeBucket(&buckets[i]);
    }

    // Free the buckets array
    free(buckets);
}

// Function to print the array
void printArray(int *array, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Main function to demonstrate bucket sort
int main() {
    int array[] = {42, 32, 12, 54, 23, 83, 66, 10, 80, 29};
    int n = sizeof(array) / sizeof(array[0]);

    printf("Original array:\n");
    printArray(array, n);

    bucketSort(array, n);

    printf("Sorted array:\n");
    printArray(array, n);

    return 0;
}