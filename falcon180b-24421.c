//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int bucketSort(int arr[], int n) {
    int i, j, min, max, range, bucket[MAX_SIZE];

    // Find the minimum and maximum elements in the array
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

    // Calculate the range of the elements in the array
    range = max - min + 1;

    // Create an empty bucket for each element in the range
    for (i = 0; i < range; i++) {
        bucket[i] = 0;
    }

    // Place each element in its corresponding bucket
    for (i = 0; i < n; i++) {
        bucket[arr[i] - min]++;
    }

    // Modify the array to have the elements in increasing order
    i = 0;
    for (j = 0; j < range; j++) {
        while (bucket[j] > 0) {
            arr[i++] = j + min;
            bucket[j]--;
        }
    }

    return 0;
}

int main() {
    int arr[] = { 7, 1, 3, 2, 9, 6, 8, 5, 4 };
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}