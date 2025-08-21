//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int n) {
    int i, j, max, min, temp;
    int bucket[MAX_SIZE];

    // Initialize all buckets to 0
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = 0;
    }

    // Find the minimum and maximum values in the array
    min = arr[0];
    max = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    // Calculate the size of each bucket
    int bucketSize = (max - min) / n;

    // Place each element in its corresponding bucket
    for (i = 0; i < n; i++) {
        j = (arr[i] - min) / bucketSize;
        bucket[j]++;
    }

    // Place elements back into the array
    i = 0;
    for (j = 0; j < MAX_SIZE; j++) {
        while (bucket[j] > 0) {
            arr[i++] = min + j * bucketSize;
            bucket[j]--;
        }
    }
}

int main() {
    int arr[] = { 3, 8, 1, 6, 2, 9, 4, 5, 7 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}