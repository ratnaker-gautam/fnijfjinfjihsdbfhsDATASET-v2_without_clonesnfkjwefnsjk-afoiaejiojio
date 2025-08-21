//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int size) {
    int i, j, n, max, min;
    int *bucket[MAX_SIZE];

    // Find the minimum and maximum values in the array
    for (i = 0; i < size; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    // Calculate the range of the array
    n = max - min + 1;

    // Create the buckets
    for (i = 0; i < n; i++) {
        bucket[i] = (int *)malloc(sizeof(int) * size);
    }

    // Place the elements in the appropriate buckets
    for (i = 0; i < size; i++) {
        j = (arr[i] - min) / (max - min) * n;
        bucket[j] = realloc(bucket[j], sizeof(int) * (size + 1));
        bucket[j][size] = arr[i];
    }

    // Merge the buckets back into the array
    for (i = 0; i < n; i++) {
        for (j = 0; j < size; j++) {
            arr[j] = bucket[i][j];
        }
    }

    // Free the memory used by the buckets
    for (i = 0; i < n; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = { 5, 3, 8, 4, 1, 7, 2, 6 };
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, size);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}