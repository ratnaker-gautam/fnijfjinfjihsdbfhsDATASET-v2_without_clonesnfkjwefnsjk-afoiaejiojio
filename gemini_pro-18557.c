//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Macros for array manipulation
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))
#define SWAP(a, b) { int temp = a; a = b; b = temp; }

// Bucket Sort Implementation
void bucketSort(int arr[], int size) {
    // Create n empty buckets
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    int numBuckets = max + 1;
    int buckets[numBuckets];
    for (int i = 0; i < numBuckets; i++) {
        buckets[i] = 0;
    }

    // Insert elements into buckets
    for (int i = 0; i < size; i++) {
        buckets[arr[i]]++;
    }

    // Sort elements in each bucket
    for (int i = 0, index = 0; i < numBuckets; i++) {
        while (buckets[i] > 0) {
            arr[index++] = i;
            buckets[i]--;
        }
    }
}

// Print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Driver code
int main() {
    int arr[] = {5, 3, 1, 7, 4, 1, 2, 8, 6};
    int size = ARRAY_SIZE(arr);

    printf("Unsorted Array: ");
    printArray(arr, size);

    bucketSort(arr, size);

    printf("Sorted Array: ");
    printArray(arr, size);

    return 0;
}