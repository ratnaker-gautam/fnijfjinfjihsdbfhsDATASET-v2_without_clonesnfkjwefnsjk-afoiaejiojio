//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int n) {
    int i, j, max, min, temp;
    int *bucket[MAX_SIZE];

    // Initialize bucket pointers
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = NULL;
    }

    // Calculate range
    max = arr[0];
    min = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    // Initialize bucket size
    int bucketSize = (max - min) / n + 1;

    // Allocate memory for buckets
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = (int *) malloc(bucketSize * sizeof(int));
    }

    // Place elements in appropriate bucket
    for (i = 0; i < n; i++) {
        j = (arr[i] - min) / bucketSize;
        if (bucket[j] == NULL) {
            bucket[j] = (int *) malloc(bucketSize * sizeof(int));
        }
        temp = (int) ((arr[i] - min) % bucketSize);
        bucket[j][temp] = arr[i];
    }

    // Concatenate buckets
    int index = 0;
    for (i = 0; i < MAX_SIZE; i++) {
        if (bucket[i]!= NULL) {
            for (j = 0; j < bucketSize; j++) {
                arr[index++] = bucket[i][j];
            }
        }
    }
}

int main() {
    int arr[] = { 5, 2, 7, 1, 9, 4, 8 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, n);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}