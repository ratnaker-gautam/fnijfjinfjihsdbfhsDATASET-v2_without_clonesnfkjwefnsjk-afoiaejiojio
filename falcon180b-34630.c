//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000

void bucket_sort(int arr[], int n) {
    int i, j, k, max, min;
    int *bucket[MAX_SIZE];

    // Create empty buckets
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = NULL;
    }

    // Place elements in appropriate buckets
    for (i = 0; i < n; i++) {
        if (arr[i] < 0) {
            arr[i] *= -1;
        }
        k = arr[i] % MAX_SIZE;
        if (bucket[k] == NULL) {
            bucket[k] = (int *)malloc(sizeof(int));
            *bucket[k] = arr[i];
        } else {
            bucket[k] = (int *)realloc(bucket[k], sizeof(int) * 2);
            bucket[k][1] = arr[i];
        }
    }

    // Merge the buckets back into the original array
    i = 0;
    for (j = 0; j < MAX_SIZE; j++) {
        if (bucket[j]!= NULL) {
            for (k = 0; k < 2; k++) {
                arr[i++] = bucket[j][k];
            }
            free(bucket[j]);
            bucket[j] = NULL;
        }
    }
}

int main() {
    int i, n;
    int arr[MAX_SIZE];

    // Fill the array with random integers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 200 - 100;
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using bucket sort
    bucket_sort(arr, MAX_SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}