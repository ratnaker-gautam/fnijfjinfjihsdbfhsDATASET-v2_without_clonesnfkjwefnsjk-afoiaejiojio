//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Define the bucket sort function
void bucketSort(int* arr, int n, int k) {
    // Create k empty buckets
    int** buckets = (int**)malloc(sizeof(int*) * k);
    for (int i = 0; i < k; i++) {
        buckets[i] = (int*)malloc(sizeof(int) * n);
        buckets[i][0] = 0;
    }

    // Distribute the elements into the buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / k;
        buckets[bucketIndex][buckets[bucketIndex][0]++] = arr[i];
    }

    // Sort each bucket
    for (int i = 0; i < k; i++) {
        if (buckets[i][0] > 1) {
            selectionSort(buckets[i], buckets[i][0]);
        }
    }

    // Concatenate the sorted buckets into the original array
    int index = 0;
    for (int i = 0; i < k; i++) {
        for (int j = 1; j <= buckets[i][0]; j++) {
            arr[index++] = buckets[i][j];
        }
    }

    // Free the allocated memory
    for (int i = 0; i < k; i++) {
        free(buckets[i]);
    }
    free(buckets);
}

// Define the selection sort function
void selectionSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

// Test the bucket sort function
int main() {
    int arr[] = { 1, 5, 3, 9, 2, 8, 4, 7, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);
    int k = 4;
    bucketSort(arr, n, k);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}