//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int size) {
    int i, j;
    int *bucket[MAX_SIZE];

    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = (int *)malloc(sizeof(int) * size);
    }

    for (i = 0; i < size; i++) {
        int index = arr[i] / 10;
        bucket[index] = realloc(bucket[index], sizeof(int) * (size + 1));
        bucket[index][size] = arr[i];
    }

    for (i = 0; i < size; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (bucket[j][i]!= -1) {
                arr[i] = bucket[j][i];
            }
        }
    }

    for (i = 0; i < MAX_SIZE; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = { 34, 56, 12, 89, 67, 78, 45, 23 };
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, size);

    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}