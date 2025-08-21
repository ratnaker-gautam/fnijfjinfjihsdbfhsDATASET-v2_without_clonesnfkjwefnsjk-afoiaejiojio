//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100000
#define BUCKET_SIZE 10

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void bucketSort(int arr[], int n) {
    int i, j, k, index;
    int* bucket[BUCKET_SIZE];

    for (i = 0; i < BUCKET_SIZE; i++) {
        bucket[i] = malloc(sizeof(int) * n);
    }

    for (i = 0; i < n; i++) {
        index = arr[i] / (MAX / BUCKET_SIZE);
        bucket[index] = realloc(bucket[index], sizeof(int) * (n + 1));
        bucket[index][n] = arr[i];
    }

    for (i = 0; i < BUCKET_SIZE; i++) {
        for (j = 0; j < n; j++) {
            swap(&bucket[i][j], &bucket[i][j + 1]);
        }
    }

    for (i = 0, k = 0; i < BUCKET_SIZE; i++) {
        for (j = 0; j < n; j++) {
            arr[k++] = bucket[i][j];
        }
    }

    for (i = 0; i < BUCKET_SIZE; i++) {
        free(bucket[i]);
    }
}

int main() {
    int i, n;
    int arr[MAX];

    srand(time(NULL));

    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % 100000;
    }

    printf("Before sorting:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, MAX);

    printf("After sorting:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}