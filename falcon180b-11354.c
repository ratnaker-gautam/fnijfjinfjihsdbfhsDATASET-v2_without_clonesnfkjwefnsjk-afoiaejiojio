//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bucketSort(int arr[], int size) {
    int i, j, n;
    int *bucket[MAX];

    // Counting the number of elements in the array
    for (i = 0; i < size; i++) {
        if (arr[i] < 0)
            printf("Invalid input\n");
    }

    // Creating empty buckets
    for (i = 0; i < MAX; i++) {
        bucket[i] = (int*) malloc(1 * sizeof(int));
    }

    // Putting elements in the bucket
    for (i = 0; i < size; i++) {
        n = arr[i] * MAX / (MAX - 1);
        bucket[n] = (int*) realloc(bucket[n], (n + 1) * sizeof(int));
        bucket[n][n] = arr[i];
    }

    // Sorting the elements in the bucket
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < bucket[i][0]; j++) {
            arr[j] = bucket[i][j];
        }
    }

    // Freeing the memory
    for (i = 0; i < MAX; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = { 1, 5, 2, 9, 3, 7, 4, 8, 6 };
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, size);

    printf("\nSorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}