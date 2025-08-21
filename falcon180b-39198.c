//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000 // Maximum size of the array

void bucketSort(int arr[], int n) {
    int i, j;
    int *bucket[MAX_SIZE]; // Array of buckets

    // Create empty buckets
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = (int *)malloc(sizeof(int));
    }

    // Put elements in buckets
    for (i = 0; i < n; i++) {
        int index = arr[i] * MAX_SIZE / (n - 1); // Calculate the index of the bucket
        bucket[index] = (int *)realloc(bucket[index], sizeof(int) * (n - 1)); // Reallocate memory if necessary
        bucket[index][n - 1 - i] = arr[i]; // Add element to the bucket
    }

    // Sort the buckets and concatenate them
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (bucket[j]!= NULL) {
                int k = 0;
                while (k < n - 1 - i && bucket[j][k]!= NULL) {
                    int temp = bucket[j][k];
                    bucket[j][k] = bucket[j][k + 1];
                    bucket[j][k + 1] = temp;
                    k++;
                }
            }
        }
        for (j = 0; j < MAX_SIZE; j++) {
            if (bucket[j]!= NULL) {
                int k = n - 1 - i;
                while (k < n - 1 && bucket[j][k]!= NULL) {
                    arr[i + k] = bucket[j][k];
                    k++;
                }
            }
        }
    }

    // Free the memory used by the buckets
    for (i = 0; i < MAX_SIZE; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = { 10, 7, 8, 9, 1, 5 };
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