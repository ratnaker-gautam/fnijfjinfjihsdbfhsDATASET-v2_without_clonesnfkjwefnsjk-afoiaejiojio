//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

void bucketSort(int arr[], int n) {
    int i, j, count[MAX_SIZE] = {0};
    int *bucket[MAX_SIZE];

    // Create empty buckets
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = (int *)malloc(n * sizeof(int));
    }

    // Place elements in appropriate buckets
    for (i = 0; i < n; i++) {
        count[arr[i] / 10]++;
    }

    for (i = 0; i < n; i++) {
        j = arr[i] / 10;
        bucket[j][count[j]++] = arr[i];
    }

    // Merge the buckets back into the original array
    int k = 0;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < count[i]; j++) {
            arr[k++] = bucket[i][j];
        }
    }

    // Free memory used by buckets
    for (i = 0; i < MAX_SIZE; i++) {
        free(bucket[i]);
    }
}

int main() {
    int i, n;

    srand(time(NULL));
    n = rand() % MAX_SIZE + 1;

    // Generate random array of integers
    int arr[n];
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using bucket sort
    bucketSort(arr, n);

    // Print sorted array
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}