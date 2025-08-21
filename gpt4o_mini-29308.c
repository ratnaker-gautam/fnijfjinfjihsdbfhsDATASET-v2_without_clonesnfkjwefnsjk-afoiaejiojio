//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BUCKETS 10
#define MAX_VALUE 100
#define ARRAY_SIZE 50

// Function to initialize buckets
void initializeBuckets(int buckets[NUM_BUCKETS][ARRAY_SIZE], int bucketSizes[NUM_BUCKETS]) {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        bucketSizes[i] = 0; // Initialize bucket sizes to 0
    }
}

// Function to distribute elements into buckets
void distributeToBuckets(int arr[], int n, int buckets[NUM_BUCKETS][ARRAY_SIZE], int bucketSizes[NUM_BUCKETS]) {
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] * NUM_BUCKETS / (MAX_VALUE + 1);
        buckets[bucketIndex][bucketSizes[bucketIndex]] = arr[i];
        bucketSizes[bucketIndex]++;
    }
}

// Function to sort individual buckets
void insertionSort(int bucket[], int size) {
    for (int i = 1; i < size; i++) {
        int key = bucket[i];
        int j = i - 1;
        while (j >= 0 && bucket[j] > key) {
            bucket[j + 1] = bucket[j];
            j--;
        }
        bucket[j + 1] = key;
    }
}

// Function to concatenate buckets into the original array
void concatenateBuckets(int arr[], int buckets[NUM_BUCKETS][ARRAY_SIZE], int bucketSizes[NUM_BUCKETS]) {
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < bucketSizes[i]; j++) {
            arr[index++] = buckets[i][j];
        }
    }
}

// Main function to perform bucket sort
void bucketSort(int arr[], int n) {
    int buckets[NUM_BUCKETS][ARRAY_SIZE]; // Buckets for sorting
    int bucketSizes[NUM_BUCKETS]; // Array to hold sizes of each bucket

    // Initialize buckets
    initializeBuckets(buckets, bucketSizes);

    // Distribute numbers into buckets
    distributeToBuckets(arr, n, buckets, bucketSizes);

    // Sort each bucket and concatenate
    for (int i = 0; i < NUM_BUCKETS; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]);
        }
    }
    concatenateBuckets(arr, buckets, bucketSizes);
}

// Function to print the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to generate a random array
void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % (MAX_VALUE + 1); // Number between 0 and MAX_VALUE
    }
}

// Program execution starts here
int main() {
    srand(time(NULL)); // Seed random number generator
    int arr[ARRAY_SIZE];

    // Generate random array
    generateRandomArray(arr, ARRAY_SIZE);
    printf("Original array:\n");
    printArray(arr, ARRAY_SIZE);

    // Sort the array using bucket sort
    bucketSort(arr, ARRAY_SIZE);
    
    // Print sorted array
    printf("Sorted array:\n");
    printArray(arr, ARRAY_SIZE);

    return 0;
}