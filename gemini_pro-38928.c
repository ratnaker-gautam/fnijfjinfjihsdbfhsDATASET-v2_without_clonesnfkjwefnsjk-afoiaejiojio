//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10

typedef struct bucket {
    int *data;
    int size;
    int capacity;
} bucket;

void bucket_init(bucket *b, int capacity) {
    b->data = malloc(sizeof(int) * capacity);
    b->size = 0;
    b->capacity = capacity;
}

void bucket_destroy(bucket *b) {
    free(b->data);
}

void bucket_insert(bucket *b, int value) {
    if (b->size == b->capacity) {
        b->capacity *= 2;
        b->data = realloc(b->data, sizeof(int) * b->capacity);
    }
    b->data[b->size++] = value;
}

void bucket_sort(int *data, int size) {
    bucket buckets[BUCKET_COUNT];
    for (int i = 0; i < BUCKET_COUNT; i++) {
        bucket_init(&buckets[i], size / BUCKET_COUNT);
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = data[i] / BUCKET_COUNT;
        bucket_insert(&buckets[bucket_index], data[i]);
    }

    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            data[index++] = buckets[i].data[j];
        }
        bucket_destroy(&buckets[i]);
    }
}

int main() {
    int data[] = {5, 3, 1, 7, 4, 10, 9, 2, 8, 6};
    int size = sizeof(data) / sizeof(data[0]);

    bucket_sort(data, size);

    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}