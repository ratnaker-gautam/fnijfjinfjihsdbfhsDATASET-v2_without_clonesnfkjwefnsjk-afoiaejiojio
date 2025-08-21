//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10

typedef struct bucket {
    int *arr;
    int size;
    int capacity;
} bucket;

void bucket_init(bucket *b, int capacity) {
    b->arr = malloc(sizeof(int) * capacity);
    b->size = 0;
    b->capacity = capacity;
}

void bucket_free(bucket *b) {
    free(b->arr);
}

void bucket_insert(bucket *b, int num) {
    if (b->size == b->capacity) {
        b->capacity *= 2;
        b->arr = realloc(b->arr, sizeof(int) * b->capacity);
    }
    b->arr[b->size++] = num;
}

void bucket_sort(int *arr, int n) {
    bucket buckets[BUCKET_COUNT];
    for (int i = 0; i < BUCKET_COUNT; i++) {
        bucket_init(&buckets[i], n);
    }

    for (int i = 0; i < n; i++) {
        int bucket_index = arr[i] / BUCKET_COUNT;
        bucket_insert(&buckets[bucket_index], arr[i]);
    }

    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            printf("%d ", buckets[i].arr[j]);
        }
        bucket_free(&buckets[i]);
    }
}

int main() {
    int arr[] = {5, 3, 1, 7, 4, 1, 2, 8, 6};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucket_sort(arr, n);

    return 0;
}