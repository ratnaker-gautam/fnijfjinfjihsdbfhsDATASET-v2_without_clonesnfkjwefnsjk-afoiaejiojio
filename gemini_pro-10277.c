//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Macro to get the maximum element in an array
#define max(arr, n) ({ \
    int i, max = arr[0]; \
    for (i = 1; i < n; i++) \
        if (arr[i] > max) \
            max = arr[i]; \
    max; \
})

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    // Create n empty buckets
    int buckets[n];
    for (int i = 0; i < n; i++)
        buckets[i] = 0;

    // Find the maximum element in the array
    int maxElement = max(arr, n);

    // Distribute elements into buckets
    for (int i = 0; i < n; i++)
        buckets[arr[i]]++;

    // Sort the elements in each bucket
    for (int i = 0; i < n; i++) {
        // If there are elements in the bucket, sort them using insertion sort
        if (buckets[i] > 0) {
            int bucket[buckets[i]];
            int j, k;
            for (j = 0, k = 0; j < n; j++) {
                if (arr[j] == i)
                    bucket[k++] = arr[j];
            }
            insertionSort(bucket, buckets[i]);
            
            // Put the sorted elements back into the original array
            for (j = 0, k = 0; j < n; j++) {
                if (arr[j] == i)
                    arr[j] = bucket[k++];
            }
        }
    }
}

// Function to perform insertion sort on a bucket
void insertionSort(int bucket[], int n) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = bucket[i];
        j = i - 1;
        while (j >= 0 && bucket[j] > key) {
            bucket[j + 1] = bucket[j];
            j--;
        }
        bucket[j + 1] = key;
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    // Get the size of the array
    int n;
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    // Get the elements of the array
    int arr[n];
    printf("Enter the elements of the array: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    // Sort the array using bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}