//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 50

typedef struct {
    int bottom;
    int top;
    int *data;
} Bucket;

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void bucketSort(int arr[], int n) {
    int i, bucket, index;
    Bucket *buckets = (Bucket *)malloc(n * sizeof(Bucket));

    for (i = 0; i < n; i++) {
        bucket = arr[i] / (MAX_SIZE / n);
        index = arr[i] % (MAX_SIZE / n);
        buckets[bucket].top++;
    }

    for (i = 0; i < n; i++) {
        if (buckets[i].top) {
            buckets[i].data = (int *)malloc(buckets[i].top * sizeof(int));
            int j = 0;
            for (int k = buckets[i].bottom; k < buckets[i].bottom + buckets[i].top; k++) {
                buckets[i].data[j] = arr[k];
                j++;
            }
            qsort(buckets[i].data, buckets[i].top, sizeof(int), partition);
            for (int j = 0; j < buckets[i].top; j++) {
                arr[buckets[i].bottom + j] = buckets[i].data[j];
            }
            free(buckets[i].data);
        }
    }

    free(buckets);
}

int main() {
    int arr[] = {64, 34, 25, 12, 22, 11, 11, 50, 45, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Given Array:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    bucketSort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}