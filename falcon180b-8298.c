//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int size) {
    int i, j, k, n, count[MAX_SIZE] = {0};
    int *bucket[MAX_SIZE];

    // Initialize buckets
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = (int *)malloc(size * sizeof(int));
    }

    // Place elements in buckets
    for (i = 0; i < size; i++) {
        n = arr[i] * MAX_SIZE;
        count[n]++;
    }

    for (i = 0; i < MAX_SIZE; i++) {
        k = 0;
        for (j = 0; j < size; j++) {
            if (count[i] > 0) {
                bucket[i][k++] = arr[j];
                count[i]--;
            }
        }
    }

    // Merge buckets back into original array
    for (i = 0; i < size; i++) {
        k = 0;
        for (j = 0; j < MAX_SIZE; j++) {
            if (bucket[j][k]!= -1) {
                arr[i] = bucket[j][k++];
            }
        }
    }

    // Free memory
    for (i = 0; i < MAX_SIZE; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = {10, 7, 8, 9, 1, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, size);

    printf("After sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}