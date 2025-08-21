//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000
#define BUCKET_COUNT 10

// Function to get the index of the bucket
int getBucketIndex(int value) {
    return value / (MAX / BUCKET_COUNT);
}

// Function to perform insertion sort on an array
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// The bucket sort algorithm
void bucketSort(int arr[], int n) {
    // Create buckets
    int** buckets = (int**)malloc(BUCKET_COUNT * sizeof(int*));
    int* bucketSizes = (int*)calloc(BUCKET_COUNT, sizeof(int));

    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = (int*)malloc(n * sizeof(int));
    }

    // Distribute the elements into buckets
    for (int i = 0; i < n; i++) {
        int index = getBucketIndex(arr[i]);
        buckets[index][bucketSizes[index]] = arr[i];
        bucketSizes[index]++;
    }

    // Sort each bucket and merge them
    int sortedIndex = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]);
            for (int j = 0; j < bucketSizes[i]; j++) {
                arr[sortedIndex++] = buckets[i][j];
            }
        }
    }

    // Free allocated memory
    for (int i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

// Function to create an array of random integers
void createRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % MAX;
    }
}

// Function to print the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to execute the bucket sort
int main() {
    srand(time(NULL)); // Seed the random number generator
    int n = 20; // Size of the array
    int arr[n];

    // Create a random array
    createRandomArray(arr, n);
    
    printf("Unsorted array:\n");
    printArray(arr, n);

    // Perform bucket sort
    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}