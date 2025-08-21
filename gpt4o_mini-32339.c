//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform insertion sort on the array
void insertionSort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // Move elements of arr[0..i-1], that are greater than key,
        // to one position ahead of their current position
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(int *arr, int n) {
    if (n <= 0) {
        printf("Array size should be greater than 0.\n");
        return;
    }

    // Step 1: Create buckets and initialize them
    int bucketCount = 10; // Let's say we're sorting 0-99, hence 10 buckets
    int **buckets = malloc(bucketCount * sizeof(int *));
    int *bucketSizes = malloc(bucketCount * sizeof(int));
    
    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = malloc(n * sizeof(int));
        bucketSizes[i] = 0;
    }

    // Step 2: Distribute input array elements into buckets based on their values
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / 10; // Assuming arr[i] is in range 0-99
        if (bucketIndex >= bucketCount) {
            bucketIndex = bucketCount - 1; // Handle the edge case
        }
        buckets[bucketIndex][bucketSizes[bucketIndex]] = arr[i];
        bucketSizes[bucketIndex]++;
    }

    // Step 3: Sort individual buckets and collect them in sorted order
    int index = 0;
    for (int i = 0; i < bucketCount; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]);
            for (int j = 0; j < bucketSizes[i]; j++) {
                arr[index++] = buckets[i][j];
            }
        }
    }

    // Step 4: Clean up memory
    for (int i = 0; i < bucketCount; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

// Function to print the array
void printArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to demonstrate the bucket sort
int main() {
    // Let's experiment with some data; What's our array gonna look like?
    int arr[] = {42, 32, 54, 73, 12, 89, 95, 10, 28, 67, 53, 45, 77};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: \n");
    printArray(arr, n);

    // Now, let's see the magic of bucket sort
    bucketSort(arr, n);
    
    printf("Sorted array: \n");
    printArray(arr, n);

    return 0;
}