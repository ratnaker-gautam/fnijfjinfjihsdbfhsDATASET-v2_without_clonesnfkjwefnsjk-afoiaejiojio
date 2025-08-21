//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to find the maximum element in an array
int findMax(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to perform bucket sort
void bucketSort(int arr[], int size) {
    int max = findMax(arr, size);
    int bucketSize = max / (MAX_SIZE - 1);
    int numBuckets = max / bucketSize + 1;
    int *buckets[MAX_SIZE];
    for (int i = 0; i < numBuckets; i++) {
        buckets[i] = (int *)malloc(sizeof(int) * MAX_SIZE);
    }
    for (int i = 0; i < size; i++) {
        int bucketIndex = arr[i] / bucketSize;
        int indexInBucket = 0;
        while (buckets[bucketIndex][indexInBucket]!= -1) {
            indexInBucket++;
        }
        buckets[bucketIndex][indexInBucket] = arr[i];
    }
    int j = 0;
    for (int i = 0; i < numBuckets; i++) {
        int indexInBucket = 0;
        while (buckets[i][indexInBucket]!= -1) {
            arr[j++] = buckets[i][indexInBucket++];
        }
    }
}

// Function to print an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function
int main() {
    int arr[] = { 5, 2, 8, 1, 7, 3, 6, 4 };
    int size = sizeof(arr) / sizeof(arr[0]);
    printf("Original array:\n");
    printArray(arr, size);
    bucketSort(arr, size);
    printf("Sorted array:\n");
    printArray(arr, size);
    return 0;
}