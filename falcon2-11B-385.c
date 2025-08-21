//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>

void bucketSort(int arr[], int size) {
    int bucket[100] = {0};
    int max = arr[0];
    int i, j, k;

    // Find the maximum value in the array
    for (i = 0; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    // Initialize the bucket array
    for (i = 0; i < 100; i++) {
        bucket[i] = 0;
    }

    // Put elements in their respective buckets
    for (i = 0; i < size; i++) {
        bucket[arr[i] / max]++;
    }

    // Sort elements in each bucket
    for (i = 1; i < 100; i++) {
        bucket[i] += bucket[i - 1];
    }

    // Put sorted elements in the original array
    for (i = 0; i < size; i++) {
        for (j = 0; j < 100; j++) {
            if (bucket[j] > 0) {
                arr[i] = j * max + 1;
                bucket[j]--;
                i++;
                break;
            }
        }
    }
}

int main() {
    int arr[] = {12, -5, 8, -2, 15, 20, -3};
    int size = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, size);

    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}