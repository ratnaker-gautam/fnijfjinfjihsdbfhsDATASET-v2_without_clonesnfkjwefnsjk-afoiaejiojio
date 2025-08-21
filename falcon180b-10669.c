//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

int main() {
    int arr[MAX_SIZE], n, i;
    float range, bucket_size;
    int *bucket[MAX_SIZE];

    // Initialize bucket array
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = (int *)malloc(sizeof(int) * MAX_SIZE);
    }

    // Get array size from user
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    // Get array elements from user
    printf("Enter the array elements: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Calculate range of array
    range = arr[n - 1] - arr[0];

    // Calculate bucket size
    bucket_size = range / MAX_SIZE;

    // Distribute array elements into buckets
    for (i = 0; i < n; i++) {
        int bucket_index = (int)((arr[i] - arr[0]) / bucket_size);
        int j;
        for (j = 0; j < MAX_SIZE; j++) {
            if (bucket[bucket_index][j] == 0) {
                bucket[bucket_index][j] = arr[i];
                break;
            }
        }
    }

    // Sort each bucket using insertion sort
    for (i = 0; i < MAX_SIZE; i++) {
        int j;
        for (j = 1; j < MAX_SIZE; j++) {
            int key = bucket[i][j - 1];
            int k = j - 1;
            while (k >= 0 && bucket[i][k] > key) {
                bucket[i][k + 1] = bucket[i][k];
                k--;
            }
            bucket[i][k + 1] = key;
        }
    }

    // Merge sorted buckets into original array
    int k = 0;
    for (i = 0; i < MAX_SIZE; i++) {
        int j = 0;
        while (j < MAX_SIZE && bucket[i][j]!= 0) {
            arr[k++] = bucket[i][j++];
        }
    }

    // Print sorted array
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Free allocated memory
    for (i = 0; i < MAX_SIZE; i++) {
        free(bucket[i]);
    }

    return 0;
}