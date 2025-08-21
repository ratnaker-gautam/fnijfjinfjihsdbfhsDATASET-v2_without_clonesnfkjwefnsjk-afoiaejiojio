//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define MAX_VALUE and BUCKET_SIZE for the sorting range
#define MAX_VALUE 100
#define BUCKET_SIZE 10
#define NUM_BUCKETS (MAX_VALUE / BUCKET_SIZE + 1)

// Function Prototypes
void bucketSort(int arr[], int n);
void insertIntoBucket(int bucket[], int value, int *size);
void printArray(int arr[], int n);
void clearBucket(int bucket[], int size);

// Main Function - Entry point
int main() {
    printf("===================================\n");
    printf("       BUCKET SORT IMPLEMENTATION  \n");
    printf("===================================\n");

    // Sample input array
    int arr[] = {42, 32, 54, 12, 56, 24, 8, 78, 91, 0, 100};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Array Before Sorting:\n");
    printArray(arr, n);

    // Perform Bucket Sort
    bucketSort(arr, n);

    printf("Array After Sorting:\n");
    printArray(arr, n);

    return 0;
}

// Function to perform Bucket Sort
void bucketSort(int arr[], int n) {
    // Array to hold buckets
    int buckets[NUM_BUCKETS][BUCKET_SIZE];
    int bucketSizes[NUM_BUCKETS] = {0};

    // Distributing input array elements into buckets
    for(int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / BUCKET_SIZE;
        insertIntoBucket(buckets[bucketIndex], arr[i], &bucketSizes[bucketIndex]);
    }

    // Sorting individual buckets using simple insertion sort
    for(int i = 0; i < NUM_BUCKETS; i++) {
        // Sorting the current bucket
        for(int j = 1; j < bucketSizes[i]; j++) {
            int key = buckets[i][j];
            int k = j - 1;

            // Move elements that are greater than key
            // to one position ahead of their current
            // position
            while(k >= 0 && buckets[i][k] > key) {
                buckets[i][k + 1] = buckets[i][k];
                k = k - 1;
            }
            buckets[i][k + 1] = key;
        }
    }

    // Merging the sorted buckets back into arr
    int index = 0;
    for(int i = 0; i < NUM_BUCKETS; i++) {
        for(int j = 0; j < bucketSizes[i]; j++) {
            arr[index++] = buckets[i][j];
        }
    }
}

// Function to insert a value into a specific bucket
void insertIntoBucket(int bucket[], int value, int *size) {
    if(*size < BUCKET_SIZE) {
        bucket[(*size)++] = value;
    } else {
        printf("Bucket overflow! Cannot insert %d\n", value);
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to clear a bucket
void clearBucket(int bucket[], int size) {
    for(int i = 0; i < size; i++) {
        bucket[i] = 0; // Set to zero
    }
}