//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100000
#define M 10000

int arr[N];
int bucket[M];

void init() {
    int i;
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        arr[i] = rand() % M;
    }
}

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void bucketSort(int n, int *arr) {
    int i, j;
    int max = arr[0];
    int min = arr[0];

    for (i = 0; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    int range = max - min + 1;
    int bucketSize = range / n;

    for (i = 0; i < n; i++) {
        bucket[i] = 0;
    }

    for (i = 0; i < n; i++) {
        int index = (arr[i] - min) / bucketSize;
        bucket[index]++;
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < bucket[i]; j++) {
            arr[i * bucketSize + j * bucketSize + min] = arr[i];
        }
    }
}

int main() {
    init();
    bucketSort(N, arr);
    int i;
    printf("Sorted array:\n");
    for (i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}