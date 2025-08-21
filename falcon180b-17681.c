//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_RANGE 1000000

int main() {
    int i, j, n, range, *arr;
    double start, end;

    srand(time(NULL));
    n = rand() % MAX_SIZE + 1;
    range = rand() % MAX_RANGE + 1;

    arr = (int*) malloc(n * sizeof(int));

    for (i = 0; i < n; i++) {
        arr[i] = rand() % range;
    }

    start = clock();
    bucketSort(arr, n, range);
    end = clock();

    printf("Bucket Sort Algorithm\n");
    printf("Number of elements: %d\n", n);
    printf("Range of elements: %d\n", range);
    printf("Time taken: %.6f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    free(arr);
    return 0;
}

void bucketSort(int *arr, int n, int range) {
    int i, j, *bucket;

    bucket = (int*) malloc(range * sizeof(int));

    for (i = 0; i < range; i++) {
        bucket[i] = 0;
    }

    for (i = 0; i < n; i++) {
        bucket[arr[i] / range]++;
    }

    for (i = 1; i < range; i++) {
        bucket[i] += bucket[i - 1];
    }

    for (i = n - 1; i >= 0; i--) {
        j = arr[i] / range;
        arr[bucket[j] - 1] = arr[i];
        bucket[j]--;
    }

    free(bucket);
}