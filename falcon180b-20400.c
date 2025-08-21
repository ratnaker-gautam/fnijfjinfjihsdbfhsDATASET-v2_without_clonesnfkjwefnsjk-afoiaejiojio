//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_RANGE 1000000

// Function to generate random numbers
void generateRandom(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_RANGE;
    }
}

// Function to perform bucket sort
void bucketSort(int arr[], int size) {
    // Create an array of empty buckets
    int buckets[MAX_RANGE];
    for (int i = 0; i < MAX_RANGE; i++) {
        buckets[i] = 0;
    }

    // Place elements in buckets
    for (int i = 0; i < size; i++) {
        buckets[arr[i]]++;
    }

    // Modify the bucket counts to get the position of each element in the sorted array
    for (int i = 1; i < MAX_RANGE; i++) {
        buckets[i] += buckets[i - 1];
    }

    // Place elements in the sorted array
    for (int i = size - 1; i >= 0; i--) {
        arr[buckets[arr[i]] - 1] = arr[i];
        buckets[arr[i]]--;
    }
}

int main() {
    // Generate random array
    int arr[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;
    generateRandom(arr, size);

    // Print unsorted array
    printf("Unsorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Perform bucket sort
    bucketSort(arr, size);

    // Print sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}