//Code Llama-13B DATASET v1.0 Category: Bucket Sort Implementation ; Style: beginner-friendly
/*
 * C Bucket Sort Implementation
 *
 * This program sorts an array of integers using the bucket sort algorithm.
 *
 * Time complexity: O(n + k), where n is the number of elements in the array and k is the number of buckets.
 * Space complexity: O(n + k), where n is the number of elements in the array and k is the number of buckets.
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_BUCKETS 100

void bucket_sort(int arr[], int n) {
    int i, j;
    int min = arr[0];
    int max = arr[0];

    // Find the minimum and maximum values in the array
    for (i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
        } else if (arr[i] > max) {
            max = arr[i];
        }
    }

    // Create an array of buckets, each bucket will hold a range of values
    int* buckets[MAX_BUCKETS];
    for (i = 0; i < MAX_BUCKETS; i++) {
        buckets[i] = (int*)malloc(sizeof(int) * n);
    }

    // Distribute the elements into the buckets
    for (i = 0; i < n; i++) {
        int bucket_index = (arr[i] - min) / (max - min) * (MAX_BUCKETS - 1);
        buckets[bucket_index][i] = arr[i];
    }

    // Sort each bucket
    for (i = 0; i < MAX_BUCKETS; i++) {
        for (j = 0; j < n; j++) {
            if (buckets[i][j] != 0) {
                printf("%d ", buckets[i][j]);
            }
        }
    }

    // Free the memory allocated for the buckets
    for (i = 0; i < MAX_BUCKETS; i++) {
        free(buckets[i]);
    }
}

int main() {
    int arr[] = {2, 4, 1, 3, 5, 7, 9, 6, 8, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    bucket_sort(arr, n);

    printf("\nSorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}