//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100000

void bucketSort(int arr[], int size) {
    int i, j, n;
    int *bucket[10] = {0};

    // Allocate memory dynamically
    for (i = 0; i < 10; i++) {
        bucket[i] = (int *)malloc(sizeof(int) * size);
    }

    // Fill the buckets
    for (i = 0; i < size; i++) {
        n = arr[i] / 10;
        bucket[n] = realloc(bucket[n], sizeof(int) * (size_t)(++bucket[n][0]));
        bucket[n][bucket[n][0]] = arr[i];
    }

    // Sort the buckets
    for (i = 0; i < 10; i++) {
        for (j = 0; j < bucket[i][0]; j++) {
            arr[j] = bucket[i][j];
        }
    }

    // Free the dynamically allocated memory
    for (i = 0; i < 10; i++) {
        free(bucket[i]);
    }
}

int main() {
    int i, n;
    int arr[SIZE];

    // Fill the array with random numbers
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using bucket sort
    bucketSort(arr, SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}