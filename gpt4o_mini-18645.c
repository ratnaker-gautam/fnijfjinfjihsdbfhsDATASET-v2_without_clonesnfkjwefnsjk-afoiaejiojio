//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100         // Maximum number of elements
#define BUCKET_COUNT 10 // Number of buckets for sorting
#define RANGE 100.0     // Range of random numbers

// Structure to represent a single bucket
typedef struct {
    float *items;
    int count;
} Bucket;

// Function to initialize buckets
void initializeBuckets(Bucket *buckets) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i].items = (float *)malloc(MAX * sizeof(float));
        buckets[i].count = 0;
    }
}

// Function for cleaning up memory used by buckets
void freeBuckets(Bucket *buckets) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i].items);
    }
}

// Function to insert an element into the appropriate bucket
void insertIntoBucket(Bucket *buckets, float value) {
    int bucketIndex = (int)(value / (RANGE / BUCKET_COUNT));
    if (bucketIndex >= BUCKET_COUNT) {
        bucketIndex = BUCKET_COUNT - 1; // Ensure index is within bounds
    }
    buckets[bucketIndex].items[buckets[bucketIndex].count++] = value;
}

// Function to perform insertion sort on a bucket
void insertionSort(float *arr, int n) {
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

// Main function to perform bucket sort
void bucketSort(float *arr, int n) {
    Bucket buckets[BUCKET_COUNT];
    initializeBuckets(buckets);

    // Distribute the numbers into buckets
    for (int i = 0; i < n; i++) {
        insertIntoBucket(buckets, arr[i]);
    }

    // Sort individual buckets and concatenate them
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (buckets[i].count > 0) {
            insertionSort(buckets[i].items, buckets[i].count);
            for (int j = 0; j < buckets[i].count; j++) {
                arr[index++] = buckets[i].items[j];
            }
        }
    }

    // Clean up
    freeBuckets(buckets);
}

// Function to generate random numbers and store them in an array
void generateRandomNumbers(float *arr, int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = (float)(rand() % ((int)RANGE + 1));
    }
}

// Function to print the array
void printArray(float *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

// Main entry point of the program
int main() {
    float arr[MAX];
    int n = 20; // Number of elements to be sorted

    // Generate random numbers
    generateRandomNumbers(arr, n);

    printf("Unsorted array:\n");
    printArray(arr, n);

    // Perform bucket sort
    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}