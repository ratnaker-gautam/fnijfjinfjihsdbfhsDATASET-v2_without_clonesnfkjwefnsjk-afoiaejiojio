//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a bucket
struct Bucket {
    int *array;
    int size;
};

// Function to create a bucket
struct Bucket* createBucket() {
    struct Bucket* bucket = (struct Bucket*)malloc(sizeof(struct Bucket));
    bucket->array = (int*)malloc(0 * sizeof(int)); // initially empty
    bucket->size = 0;
    return bucket;
}

// Function to add an element to the bucket
void addToBucket(struct Bucket* bucket, int value) {
    bucket->array = (int*)realloc(bucket->array, (bucket->size + 1) * sizeof(int));
    bucket->array[bucket->size] = value;
    bucket->size++;
}

// Function to sort a given bucket using insertion sort
void sortBucket(struct Bucket* bucket) {
    for (int i = 1; i < bucket->size; i++) {
        int key = bucket->array[i];
        int j = i - 1;

        // Move elements of bucket->array[0..i-1] that are greater than key
        // to one position ahead of their current position
        while (j >= 0 && bucket->array[j] > key) {
            bucket->array[j + 1] = bucket->array[j];
            j--;
        }
        bucket->array[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(int *arr, int n) {
    // Step 1: Create buckets
    int maxValue = arr[0];
    int minValue = arr[0];
    
    // Find the maximum and minimum values
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxValue) {
            maxValue = arr[i];
        }
        if (arr[i] < minValue) {
            minValue = arr[i];
        }
    }

    int bucketCount = (maxValue - minValue) / 10 + 1; // Number of buckets
    struct Bucket** buckets = (struct Bucket**)malloc(bucketCount * sizeof(struct Bucket*));
    
    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = createBucket();
    }

    // Step 2: Distribute input array values into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (arr[i] - minValue) / 10; // Determine the correct bucket
        addToBucket(buckets[bucketIndex], arr[i]);
    }

    // Step 3: Sort each bucket and merge the results
    int index = 0;
    for (int i = 0; i < bucketCount; i++) {
        sortBucket(buckets[i]);

        // Merge the sorted buckets back into the original array
        for (int j = 0; j < buckets[i]->size; j++) {
            arr[index++] = buckets[i]->array[j];
        }

        // Free the memory allocated for the bucket
        free(buckets[i]->array);
        free(buckets[i]);
    }

    // Free the bucket array
    free(buckets);
}

void printArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {29, 25, 3, 49, 9, 37, 21, 43};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}