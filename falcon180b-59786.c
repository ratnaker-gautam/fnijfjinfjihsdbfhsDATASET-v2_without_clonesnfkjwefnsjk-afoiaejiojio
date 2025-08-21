//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

void bucketSort(int arr[], int n) {
    int i, j, max, min, range, bucket[MAX_SIZE];

    // Find the range of the array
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

    // Calculate the range and initialize the buckets
    range = max - min + 1;
    for (i = 0; i < range; i++) {
        bucket[i] = 0;
    }

    // Place the elements in the appropriate bucket
    for (i = 0; i < n; i++) {
        j = arr[i] - min;
        bucket[j]++;
    }

    // Sort the buckets and place the elements in the array
    for (i = 0; i < range; i++) {
        for (j = 0; j < bucket[i]; j++) {
            arr[j * range + i + min] = i + min;
        }
    }
}

int main() {
    int arr[] = { 5, 7, 1, 3, 9, 2, 6, 4, 8, 0 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Print the unsorted array
    printf("Unsorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}