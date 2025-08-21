//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000
#define MAX_VALUE 1000000

int main() {
    int i, j, k, n;
    int *array;
    double start_time, end_time;

    srand(time(NULL));
    n = rand() % MAX_SIZE + 1;
    array = (int *)malloc(n * sizeof(int));

    for (i = 0; i < n; i++) {
        array[i] = rand() % MAX_VALUE;
    }

    start_time = clock();
    bucket_sort(array, n);
    end_time = clock();

    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Time taken: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    free(array);
    return 0;
}

void bucket_sort(int *array, int n) {
    int i, j, min_value, max_value, range, *bucket;

    max_value = array[0];
    min_value = array[0];

    for (i = 1; i < n; i++) {
        if (array[i] > max_value) {
            max_value = array[i];
        }
        if (array[i] < min_value) {
            min_value = array[i];
        }
    }

    range = max_value - min_value + 1;
    bucket = (int *)malloc(range * sizeof(int));

    for (i = 0; i < n; i++) {
        j = (array[i] - min_value) / (MAX_VALUE / range);
        bucket[j]++;
    }

    for (i = 1; i < range; i++) {
        bucket[i] += bucket[i - 1];
    }

    for (i = n - 1; i >= 0; i--) {
        j = (array[i] - min_value) / (MAX_VALUE / range);
        bucket[j]--;
        array[bucket[j]] = array[i];
    }
}