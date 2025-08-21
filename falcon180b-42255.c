//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int n) {
    int i, j, k, max, min, range, *bucket[MAX_SIZE];
    for (i = 0; i < n; i++) {
        if (arr[i] < 0)
            arr[i] *= -1;
    }
    max = arr[0];
    min = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] > max)
            max = arr[i];
        if (arr[i] < min)
            min = arr[i];
    }
    range = max - min + 1;
    for (i = 0; i < range; i++) {
        bucket[i] = (int *) malloc(n * sizeof(int));
    }
    for (i = 0; i < n; i++) {
        k = (arr[i] - min) * (MAX_SIZE - 1) / range;
        bucket[k] = (int *) realloc(bucket[k], (++bucket[k][0]) * sizeof(int));
        bucket[k][bucket[k][0]] = arr[i];
    }
    for (i = 0; i < n; i++) {
        arr[i] = bucket[(arr[i] - min) * (MAX_SIZE - 1) / range][0];
    }
    for (i = 0; i < range; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = { 10, 7, 8, 9, 1, 5 };
    int n = sizeof(arr) / sizeof(arr[0]);
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }
    printf("Before Sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    bucketSort(arr, n);
    printf("After Sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}