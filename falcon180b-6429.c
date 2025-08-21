//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

void bucketSort(int arr[], int n) {
    int i, j, max = arr[0], min = arr[0], range, size;
    int *bucket[MAX_SIZE];

    // Find range of elements in the array
    for (i = 0; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    // Compute range of elements in the array
    range = max - min + 1;

    // Compute size of each bucket
    size = range / n;

    // Create n empty buckets
    for (i = 0; i < n; i++) {
        bucket[i] = (int *) malloc(sizeof(int) * size);
    }

    // Place elements in appropriate buckets
    for (i = 0; i < n; i++) {
        j = (arr[i] - min) / size;
        bucket[j] = realloc(bucket[j], sizeof(int) * (size + 1));
        bucket[j][size] = arr[i];
    }

    // Concatenate sorted buckets
    for (i = 0; i < n; i++) {
        for (j = 0; j < size; j++) {
            arr[i * size + j] = bucket[i][j];
        }
    }

    // Free memory used by buckets
    for (i = 0; i < n; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = { 23, 45, 12, 67, 89, 56, 34, 78, 90, 12, 34, 56, 78, 90 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, n);

    printf("\nSorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}