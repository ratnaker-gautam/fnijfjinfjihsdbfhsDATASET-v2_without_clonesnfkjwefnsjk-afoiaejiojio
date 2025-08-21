//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKETS_COUNT 10

typedef struct bucket_t {
    int *data;
    int size;
    int capacity;
} bucket_t;

void bucket_sort(int *arr, int len) {
    // Create buckets
    bucket_t buckets[BUCKETS_COUNT];
    for (int i = 0; i < BUCKETS_COUNT; i++) {
        buckets[i].data = malloc(sizeof(int) * len);
        buckets[i].size = 0;
        buckets[i].capacity = len;
    }

    // Insert elements into buckets
    for (int i = 0; i < len; i++) {
        int bucket_index = arr[i] / BUCKETS_COUNT;
        if (bucket_index == BUCKETS_COUNT) bucket_index--;

        if (buckets[bucket_index].size == buckets[bucket_index].capacity) {
            buckets[bucket_index].capacity *= 2;
            buckets[bucket_index].data = realloc(buckets[bucket_index].data, sizeof(int) * buckets[bucket_index].capacity);
        }

        buckets[bucket_index].data[buckets[bucket_index].size++] = arr[i];
    }

    // Sort elements in buckets
    for (int i = 0; i < BUCKETS_COUNT; i++) {
        qsort(buckets[i].data, buckets[i].size, sizeof(int), (int (*)(const void *, const void *))strcmp);
    }

    // Merge buckets
    int index = 0;
    for (int i = 0; i < BUCKETS_COUNT; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            arr[index++] = buckets[i].data[j];
        }

        free(buckets[i].data);
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int len = sizeof(arr) / sizeof(arr[0]);

    bucket_sort(arr, len);

    for (int i = 0; i < len; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}