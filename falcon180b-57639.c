//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to find the maximum element in an array
int findMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    int max = findMax(arr, n);
    int bucketSize = max / n;
    int* buckets[MAX_SIZE];

    // Create empty buckets
    for (int i = 0; i < MAX_SIZE; i++) {
        buckets[i] = (int*) malloc(sizeof(int) * n);
    }

    // Distribute elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / bucketSize;
        buckets[bucketIndex][i % n] = arr[i];
    }

    // Sort each bucket using insertion sort
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < n - 1; j++) {
            for (int k = j + 1; k < n; k++) {
                if (buckets[i][j] > buckets[i][k]) {
                    swap(&buckets[i][j], &buckets[i][k]);
                }
            }
        }
    }

    // Merge sorted buckets back into original array
    for (int i = 0; i < n; i++) {
        arr[i] = buckets[arr[i] / bucketSize][i % n];
    }
}

int main() {
    int arr[] = {7, 6, 3, 9, 1, 2, 5, 8, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("After sorting: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}