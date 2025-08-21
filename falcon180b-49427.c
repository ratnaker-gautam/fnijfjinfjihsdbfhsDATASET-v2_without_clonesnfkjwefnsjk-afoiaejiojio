//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

void bucketSort(int arr[], int n) {
    int i, j, k;
    int bucket[MAX_SIZE];
    int temp[MAX_SIZE];

    // Create empty buckets
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = -1;
    }

    // Place elements in buckets
    for (i = 0; i < n; i++) {
        k = arr[i] * (MAX_SIZE / n);
        if (bucket[k] == -1) {
            bucket[k] = i;
        } else {
            temp[k] = i;
        }
    }

    // Sort elements in buckets
    for (i = 0; i < MAX_SIZE; i++) {
        if (bucket[i]!= -1) {
            for (j = 0; j < temp[i]; j++) {
                temp[j] = arr[bucket[i]];
                bucket[i]++;
            }
            for (j = 0; j < temp[i]; j++) {
                arr[bucket[i]] = temp[j];
                bucket[i]++;
            }
        }
    }
}

void printArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = { 10, 7, 8, 9, 1, 5 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: ");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}