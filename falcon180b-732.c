//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

// Function to create an empty bucket array
void createBuckets(int **buckets, int size) {
    int i;
    for (i = 0; i < size; i++) {
        (*(buckets + i)) = NULL;
    }
}

// Function to insert an element into the correct bucket
void insertElement(int element, int **buckets, int size) {
    int index = element / size;
    int *currentBucket = *(buckets + index);

    if (currentBucket == NULL) {
        currentBucket = (int *) malloc(sizeof(int));
        currentBucket[0] = element;
    } else {
        int *newBucket = (int *) realloc(currentBucket, sizeof(int) * 2);
        newBucket[0] = element;
        newBucket[1] = *(currentBucket);
        *(buckets + index) = newBucket;
        free(currentBucket);
    }
}

// Function to sort the array using bucket sort
void bucketSort(int arr[], int size) {
    int **buckets;
    createBuckets(&buckets, size);

    int i;
    for (i = 0; i < size; i++) {
        insertElement(arr[i], buckets, size);
    }

    int j = 0;
    for (i = 0; i < size; i++) {
        int *currentBucket = *(buckets + i);

        while (currentBucket!= NULL) {
            arr[j++] = currentBucket[0];
            currentBucket = currentBucket[1];
        }
    }
}

// Function to print the sorted array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function
int main() {
    int arr[] = { 5, 3, 8, 4, 2, 7, 1, 6 };
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    printArray(arr, size);

    bucketSort(arr, size);

    printf("Sorted array:\n");
    printArray(arr, size);

    return 0;
}