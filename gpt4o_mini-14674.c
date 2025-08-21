//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM 1000    // Maximum number in our dataset
#define BUCKET_COUNT 10  // Number of buckets

// Function to perform insertion sort on a bucket
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    // Create buckets
    int bucket[BUCKET_COUNT][MAX_NUM];
    int bucketCount[BUCKET_COUNT];
    
    // Initialize bucket counts to 0
    for (int i = 0; i < BUCKET_COUNT; i++) {
        bucketCount[i] = 0;
    }
    
    // Place each number in a bucket
    for (int i = 0; i < n; i++) {
        int index = arr[i] * BUCKET_COUNT / (MAX_NUM + 1); // Index in the bucket
        bucket[index][bucketCount[index]] = arr[i];
        bucketCount[index]++;
    }

    // Sort each bucket and collect the results
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (bucketCount[i] > 0) {
            insertionSort(bucket[i], bucketCount[i]);
            for (int j = 0; j < bucketCount[i]; j++) {
                arr[index++] = bucket[i][j];
            }
        }
    }
}

// Function to populate an array with random numbers
void populateArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % (MAX_NUM + 1);  // Random numbers between 0 and MAX_NUM
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to demonstrate the bucket sort
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Number of elements to be sorted
    int n = 100;
    int arr[100];

    // Populate the array with random numbers
    populateArray(arr, n);
    printf("Unsorted array:\n");
    printArray(arr, n);

    // Perform bucket sort
    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}