//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define NUM_BUCKETS 10

// Structure to represent a bucket
struct Bucket {
    int *array;       // Pointer to hold elements in the bucket
    int count;       // Count of elements in the bucket
};

// Function to create a bucket
struct Bucket* createBucket() {
    struct Bucket *bucket = (struct Bucket *)malloc(sizeof(struct Bucket));
    bucket->array = (int *)malloc(sizeof(int) * 100); // Allocate initial space for elements
    bucket->count = 0;
    return bucket;
}

// Function to free the bucket memory
void freeBucket(struct Bucket *bucket) {
    free(bucket->array);
    free(bucket);
}

// Function to sort an individual bucket using insertion sort
void insertionSort(int array[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = array[i];
        j = i - 1;

        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j = j - 1;
        }
        array[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    // Create buckets
    struct Bucket **buckets = (struct Bucket **)malloc(sizeof(struct Bucket *) * NUM_BUCKETS);
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i] = createBucket();
    }

    // Determine the range of the elements
    int maxValue = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxValue) {
            maxValue = arr[i];
        }
    }
    
    // Distribute the elements into the buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (arr[i] * NUM_BUCKETS) / (maxValue + 1);
        buckets[bucketIndex]->array[buckets[bucketIndex]->count++] = arr[i];
    }

    // Sort each bucket and collect the sorted values
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        if (buckets[i]->count > 0) {
            insertionSort(buckets[i]->array, buckets[i]->count);
            for (int j = 0; j < buckets[i]->count; j++) {
                arr[index++] = buckets[i]->array[j];
            }
        }
        freeBucket(buckets[i]); // Free each bucket after sorting
    }
    free(buckets); // Free the buckets array
}

// Function to print an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to test the bucket sort implementation
int main() {
    int arr[] = { 42, 32, 77, 23, 35, 64, 12, 69, 90, 31, 58, 11, 100, 65, 85, 73 };
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original array: \n");
    printArray(arr, n);
    
    bucketSort(arr, n);
    
    printf("Sorted array: \n");
    printArray(arr, n);
    
    return 0;
}