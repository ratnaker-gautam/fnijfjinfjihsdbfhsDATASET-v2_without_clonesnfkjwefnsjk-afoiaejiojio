//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef struct Bucket {
    int capacity;
    int *data;
} Bucket;

void bucketSort(int *arr, int size, int num_buckets) {
    Bucket *buckets = malloc(num_buckets * sizeof(Bucket));

    for (int i = 0; i < num_buckets; i++) {
        buckets[i].capacity = size / num_buckets;
        if (i == num_buckets - 1)
            buckets[i].capacity %= size;
        buckets[i].data = malloc(buckets[i].capacity * sizeof(int));
    }

    clock_t start = clock();

    for (int i = 0; i < size; i++) {
        int index = floor((float)arr[i] / ((float)num_buckets / 10.0));
        if (i % 100 == 0)
            printf("\n %d element is being sorted in bucket number %d\n", i, index);
        buckets[index].data[buckets[index].capacity - index - 1] = arr[i];
    }

    int sorted_index = 0;
    for (int i = 0; i < num_buckets; i++) {
        int j = 0;
        while (j < buckets[i].capacity) {
            arr[sorted_index++] = buckets[i].data[j++];
        }
    }

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nBucket Sort took %f seconds to sort %d elements.\n", time_taken, size);

    for (int i = 0; i < num_buckets; i++) {
        free(buckets[i].data);
    }
    free(buckets);
}

int main() {
    int arr[] = {34, 7, 45, 12, 21, 50, 11, 35, 47, 26, 63, 32, 48, 61, 70, 68, 56, 73, 3, 90};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("\nBefore Sorting: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    int num_buckets = 10;
    bucketSort(arr, size, num_buckets);

    printf("\nAfter Sorting: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}