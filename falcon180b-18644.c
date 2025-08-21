//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bucketSort(int arr[], int n) {
    int i, j, min, max;
    int bucket[MAX_SIZE];

    // Find minimum and maximum values in array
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

    // Calculate range and bucket size
    int range = max - min + 1;
    int bucketSize = range / n;

    // Initialize buckets with -1
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = -1;
    }

    // Place elements in buckets
    for (i = 0; i < n; i++) {
        j = (arr[i] - min) / bucketSize;
        if (bucket[j] == -1) {
            bucket[j] = i;
        } else {
            int k = bucket[j];
            while (k!= -1) {
                k = (k + 1) % n;
            }
            bucket[j] = k;
        }
    }

    // Sort elements in buckets
    for (i = 0; i < n; i++) {
        if (bucket[i]!= -1) {
            swap(&arr[i], &arr[bucket[i]]);
        }
    }
}

int main() {
    int arr[] = { 3, 1, 4, 2, 5 };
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