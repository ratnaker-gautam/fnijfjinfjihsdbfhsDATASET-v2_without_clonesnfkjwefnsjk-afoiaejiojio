//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define NUM_BUCKETS 10

typedef struct {
    int count;
    int *data;
} bucket;

void bucket_sort(int *arr, size_t size, size_t num_buckets) {
    bucket *buckets = malloc(num_buckets * sizeof(bucket));

    memset(buckets, 0, num_buckets * sizeof(bucket));

    for (size_t i = 0; i < size; ++i) {
        int index = arr[i] % num_buckets;
        buckets[index].count++;
    }

    for (size_t i = 0; i < num_buckets; ++i) {
        if (buckets[i].count > 0) {
            buckets[i].data = malloc(buckets[i].count * sizeof(int));
            for (size_t j = 0, k = 0; j < size; ++j) {
                if (arr[j] == i) {
                    buckets[i].data[k++] = arr[j];
                }
            }
        }
    }

    size_t index = 0;
    for (size_t i = 0; i < num_buckets; ++i) {
        if (buckets[i].count > 0) {
            for (size_t j = 0; j < buckets[i].count; ++j, ++index) {
                arr[index] = buckets[i].data[j];
            }
            free(buckets[i].data);
        }
    }

    free(buckets);
}

size_t count_elements(int *arr, size_t size, int element) {
    size_t count = 0;
    for (size_t i = 0; i < size; ++i) {
        if (arr[i] == element) {
            count++;
        }
    }
    return count;
}

int main() {
    int arr[] = {3, 5, 1, 6, 2, 5, 3, 7, 1, 1, 3, 5};
    size_t size = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (size_t i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucket_sort(arr, size, NUM_BUCKETS);

    printf("After sorting:\n");
    for (size_t i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int count = count_elements(arr, size, 5);
    printf("Number of 5's: %d\n", count);

    return 0;
}