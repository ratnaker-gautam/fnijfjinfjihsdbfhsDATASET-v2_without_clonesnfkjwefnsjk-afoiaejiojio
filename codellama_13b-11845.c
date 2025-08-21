//Code Llama-13B DATASET v1.0 Category: Bucket Sort Implementation ; Style: standalone
// Bucket Sort Implementation in C

#include <stdio.h>
#include <stdlib.h>

#define NUM_BUCKETS 10
#define MAX_VALUE 100

// Function to sort an array using bucket sort
void bucketSort(int arr[], int n) {
    int i, j, bucket[NUM_BUCKETS] = {0};

    // Put each element in its respective bucket
    for (i = 0; i < n; i++) {
        bucket[arr[i] / (n / NUM_BUCKETS)]++;
    }

    // Sort each bucket and place the elements back into the array
    for (i = 0, j = 0; i < NUM_BUCKETS; i++) {
        insertionSort(bucket[i]);
        for (j = 0; j < bucket[i]; j++) {
            arr[j] = i * (n / NUM_BUCKETS) + j;
        }
    }
}

// Function to sort a bucket using insertion sort
void insertionSort(int arr[], int n) {
    int i, key, j;

    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// Function to print the sorted array
void printArray(int arr[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");
}

// Driver code
int main() {
    int arr[] = {4, 2, 7, 1, 3, 9, 6, 8, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    printArray(arr, n);

    return 0;
}