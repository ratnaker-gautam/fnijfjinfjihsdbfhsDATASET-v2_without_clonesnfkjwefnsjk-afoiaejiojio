//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

void bucketSort(int arr[], int n) {
    int buckets[n];
    int i, j, k;
    int *ptr;

    for (i = 0; i < n; i++)
        buckets[i] = 0;

    for (i = 0; i < n; i++) {
        ptr = &arr[i];
        j = *ptr;
        k = j / 10;
        while (k > 0) {
            buckets[k]++;
            k /= 10;
        }
    }

    for (i = 1; i < 10; i++) {
        for (j = 0; j < buckets[i]; j++)
            printf("%d ", i * 10 + j);
        printf("\n");
    }

    for (i = 0; i < n; i++) {
        ptr = &arr[i];
        j = *ptr;
        k = j / 10;
        while (k > 0) {
            ptr = &arr[buckets[k] - 1];
            *ptr = j;
            k /= 10;
        }
    }

    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
}

int main() {
    int arr[] = {45, 23, 56, 1, 8, 34, 2, 23, 78, 9, 78, 12, 8, 1, 56, 78, 23, 9};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    return 0;
}