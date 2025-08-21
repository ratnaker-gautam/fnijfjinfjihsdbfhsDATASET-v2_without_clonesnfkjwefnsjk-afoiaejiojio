//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

void bucketSort(int arr[], int n, int bucketSize) {
    int *buckets = (int*)malloc(sizeof(int) * bucketSize);
    if (!buckets) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        exit(1);
    }

    for (int i = 0; i < bucketSize; i++)
        buckets[i] = 0;

    for (int i = 0; i < n; i++) {
        int index = arr[i] / bucketSize;
        buckets[index]++;
    }

    for (int i = 1; i < bucketSize; i++) {
        buckets[i] += buckets[i - 1];
    }

    for (int i = bucketSize - 1; i >= 0; i--) {
        buckets[i] = buckets[i] + buckets[i + 1];
    }

    for (int i = 0; i < n; i++) {
        int index = arr[i] / bucketSize;
        int count = buckets[index];
        arr[i] = (arr[i] + count) % bucketSize;
    }

    free(buckets);
}

int main() {
    int arr[] = {5, 2, 8, 9, 1, 7, 6, 3, 4};
    int n = sizeof(arr) / sizeof(arr[0]);
    int bucketSize = 100;

    bucketSort(arr, n, bucketSize);

    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");

    return 0;
}