//Code Llama-13B DATASET v1.0 Category: Bucket Sort Implementation ; Style: realistic
// Bucket Sort Implementation in C

#include <stdio.h>
#include <stdlib.h>

// Function to sort an array using bucket sort
void bucketSort(int arr[], int n) {
    // Create n empty buckets
    int *buckets[n];
    for (int i = 0; i < n; i++) {
        buckets[i] = (int *)malloc(sizeof(int) * n);
    }

    // Put each element in its bucket
    for (int i = 0; i < n; i++) {
        int index = (arr[i] / n) % n;
        buckets[index][i] = arr[i];
    }

    // Sort each bucket using insertion sort
    for (int i = 0; i < n; i++) {
        insertionSort(buckets[i], n);
    }

    // Merge all buckets into a single sorted array
    int sortedArray[n];
    int k = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (buckets[i][j] != 0) {
                sortedArray[k] = buckets[i][j];
                k++;
            }
        }
    }

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", sortedArray[i]);
    }
    printf("\n");
}

// Function to sort an array using insertion sort
void insertionSort(int arr[], int n) {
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

// Driver code
int main() {
    int arr[] = {5, 2, 1, 3, 4, 10, 6, 7, 8, 9};
    int n = sizeof(arr) / sizeof(arr[0]);
    bucketSort(arr, n);
    return 0;
}