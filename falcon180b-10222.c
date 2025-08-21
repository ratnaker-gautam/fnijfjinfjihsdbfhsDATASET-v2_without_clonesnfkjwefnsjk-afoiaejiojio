//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define MAX_VALUE 1000

void bucketSort(int arr[], int n) {
    int i, j, index;
    int *bucket[MAX_VALUE];

    // Create empty buckets
    for (i = 0; i < MAX_VALUE; i++) {
        bucket[i] = (int *)malloc(MAX_SIZE * sizeof(int));
    }

    // Place elements in bucket
    for (i = 0; i < n; i++) {
        index = arr[i] * MAX_SIZE / MAX_VALUE;
        bucket[index] = (int *)realloc(bucket[index], (index + 1) * sizeof(int));
        bucket[index][index] = arr[i];
    }

    // Sort elements in bucket
    for (i = 0; i < MAX_VALUE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (bucket[i][j]!= 0) {
                arr[j] = bucket[i][j];
            }
        }
    }

    // Free memory
    for (i = 0; i < MAX_VALUE; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = { 34, 12, 89, 56, 67, 45, 23, 78 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("After sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}