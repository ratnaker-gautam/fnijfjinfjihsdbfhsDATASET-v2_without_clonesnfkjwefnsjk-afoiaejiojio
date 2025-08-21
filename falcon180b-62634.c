//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void* a, const void* b) {
    int* ia = (int*)a;
    int* ib = (int*)b;
    return (*ia - *ib);
}

void bucketSort(int arr[], int n) {
    int i, j;
    int* bucket[MAX_SIZE];

    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = (int*)malloc(sizeof(int) * n);
    }

    for (i = 0; i < n; i++) {
        int index = arr[i] * MAX_SIZE / (n - 1);
        bucket[index] = realloc(bucket[index], sizeof(int) * (n - i) + 1);
        bucket[index][n - i - 1] = arr[i];
    }

    for (i = 0; i < n; i++) {
        qsort(bucket[arr[i] * MAX_SIZE / (n - 1)], n - i, sizeof(int), compare);
        for (j = 0; j < n - i; j++) {
            arr[i + j] = bucket[arr[i] * MAX_SIZE / (n - 1)][j];
        }
    }

    for (i = 0; i < MAX_SIZE; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, n);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}