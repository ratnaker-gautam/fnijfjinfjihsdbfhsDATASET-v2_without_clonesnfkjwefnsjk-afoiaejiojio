//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

void bucket_sort(int arr[], int n) {
    int i, j, max, min, range, bucket_size, *bucket;
    int *temp_arr;

    max = arr[0];
    min = arr[0];

    for (i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    range = max - min + 1;
    bucket_size = range / n;

    temp_arr = (int *)malloc(n * sizeof(int));
    bucket = (int *)malloc(n * sizeof(int));

    for (i = 0; i < n; i++) {
        bucket[i] = -1;
    }

    for (i = 0; i < n; i++) {
        j = (arr[i] - min) / bucket_size;
        if (bucket[j] == -1) {
            bucket[j] = i;
        } else {
            temp_arr[bucket[j]] = arr[i];
            arr[i] = arr[bucket[j]];
            bucket[j] = i;
        }
    }

    for (i = 0; i < n; i++) {
        arr[i] = temp_arr[i];
    }

    for (i = 0; i < n; i++) {
        if (bucket[i]!= -1) {
            bucket_sort(arr, bucket_size);
        }
    }

    free(temp_arr);
    free(bucket);
}

int main() {
    int arr[] = { 3, 7, 1, 9, 2, 6, 8, 5, 4 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    bucket_sort(arr, n);

    printf("\nSorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}