//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000
#define BUCKET_SIZE 10

// Function to create an empty bucket
void createBucket(int bucket[], int size) {
    for (int i = 0; i < size; i++) {
        bucket[i] = 0;
    }
}

// Function to add an element to a bucket
void addToBucket(int bucket[], int size, int element) {
    int index = element / BUCKET_SIZE;
    bucket[index]++;
}

// Function to sort the array using bucket sort
void bucketSort(int arr[], int size) {
    int bucket[MAX_SIZE];

    // Create empty buckets
    createBucket(bucket, MAX_SIZE);

    // Add elements to buckets
    for (int i = 0; i < size; i++) {
        addToBucket(bucket, MAX_SIZE, arr[i]);
    }

    // Sort the array
    for (int i = 0; i < size; i++) {
        int index = arr[i] / BUCKET_SIZE;
        arr[i] = bucket[index] * BUCKET_SIZE + i;
        bucket[index]++;
    }
}

// Function to print the sorted array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = { 5, 2, 9, 1, 5, 6, 3, 8, 4, 7 };
    int size = sizeof(arr) / sizeof(arr[0]);

    // Sort the array
    bucketSort(arr, size);

    // Print the sorted array
    printf("Sorted array: ");
    printArray(arr, size);

    return 0;
}