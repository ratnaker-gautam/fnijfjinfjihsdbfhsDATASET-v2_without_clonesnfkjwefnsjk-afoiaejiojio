//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define NUMBERS 10  // Number of elements in the array
#define BUCKET_SIZE 5  // Maximum value in each bucket

// Declare a struct for the bucket node
typedef struct Bucket {
    int *arr;
    int count;
} Bucket;

// Function to create a bucket
Bucket* createBucket() {
    Bucket *bucket = (Bucket*)malloc(sizeof(Bucket));
    bucket->arr = (int*)malloc(BUCKET_SIZE * sizeof(int));
    bucket->count = 0;
    return bucket;
}

// Function to free bucket memory
void freeBucket(Bucket *bucket) {
    free(bucket->arr);
    free(bucket);
}

// Function to sort an individual bucket using insertion sort
void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        
        // Move elements greater than key to one position ahead of their current position
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Function to perform Bucket Sort
void bucketSort(int arr[], int n) {
    // Create buckets
    Bucket **buckets = (Bucket**)malloc(NUMBERS * sizeof(Bucket*));
    for (int i = 0; i < NUMBERS; i++) {
        buckets[i] = createBucket();
    }

    // Distribute the input array elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / BUCKET_SIZE;
        if (bucketIndex >= NUMBERS) {
            bucketIndex = NUMBERS - 1; // Handle out of upper range
        }
        buckets[bucketIndex]->arr[buckets[bucketIndex]->count++] = arr[i];
    }

    // Sort each bucket
    for (int i = 0; i < NUMBERS; i++) {
        if (buckets[i]->count > 0) {
            insertionSort(buckets[i]->arr, buckets[i]->count);
        }
    }

    // Collect the elements from buckets
    int index = 0;
    for (int i = 0; i < NUMBERS; i++) {
        for (int j = 0; j < buckets[i]->count; j++) {
            arr[index++] = buckets[i]->arr[j];
        }
    }

    // Free memory allocated for buckets
    for (int i = 0; i < NUMBERS; i++) {
        freeBucket(buckets[i]);
    }
    free(buckets);
}

// Function to print the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// The main function to test the bucket sort implementation
int main() {
    int arr[NUMBERS] = {29, 25, 3, 49, 9, 37, 21, 43, 28, 10};
    
    printf("Original array: \n");
    printArray(arr, NUMBERS);
    
    bucketSort(arr, NUMBERS);
    
    printf("Sorted array: \n");
    printArray(arr, NUMBERS);
    
    return 0;
}