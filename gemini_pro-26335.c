//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>

// Function to sort the array using bucket sort
void bucketSort(int *arr, int n) {
    // Create n empty buckets
    int **buckets = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        buckets[i] = (int *)malloc(n * sizeof(int));
    }

    // Initialize all buckets to empty
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            buckets[i][j] = 0;
        }
    }

    // Distribute elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / n;
        buckets[bucketIndex][arr[i] % n] = arr[i];
    }

    // Sort each bucket individually
    for (int i = 0; i < n; i++) {
        insertionSort(buckets[i], n);
    }

    // Concatenate all buckets into arr
    int index = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            arr[index++] = buckets[i][j];
        }
    }

    // Free memory allocated for buckets
    for (int i = 0; i < n; i++) {
        free(buckets[i]);
    }
    free(buckets);
}

// Function to sort an array using insertion sort
void insertionSort(int *arr, int n) {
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

// Function to print an array
void printArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Driver code to test the bucket sort function
int main() {
    int arr[] = {98, 25, 43, 17, 89, 56, 12, 34, 78, 65};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}