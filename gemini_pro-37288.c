//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>

#define BUCKET_COUNT 10

typedef struct {
    int *elements;
    size_t size;
    size_t capacity;
} bucket_t;

bucket_t *bucket_create(size_t capacity) {
    bucket_t *bucket = malloc(sizeof(bucket_t));
    if (bucket == NULL) {
        return NULL;
    }
    bucket->elements = malloc(sizeof(int) * capacity);
    if (bucket->elements == NULL) {
        free(bucket);
        return NULL;
    }
    bucket->size = 0;
    bucket->capacity = capacity;
    return bucket;
}

void bucket_destroy(bucket_t *bucket) {
    free(bucket->elements);
    free(bucket);
}

int bucket_insert(bucket_t *bucket, int element) {
    if (bucket->size == bucket->capacity) {
        return -1;
    }
    bucket->elements[bucket->size++] = element;
    return 0;
}

void bucket_sort(int *array, size_t size) {
    bucket_t **buckets = malloc(sizeof(bucket_t *) * BUCKET_COUNT);
    if (buckets == NULL) {
        return;
    }
    for (size_t i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = bucket_create(size / BUCKET_COUNT);
        if (buckets[i] == NULL) {
            for (size_t j = 0; j < i; j++) {
                bucket_destroy(buckets[j]);
            }
            free(buckets);
            return;
        }
    }
    for (size_t i = 0; i < size; i++) {
        size_t bucket_index = array[i] / BUCKET_COUNT;
        if (bucket_insert(buckets[bucket_index], array[i]) != 0) {
            for (size_t j = 0; j < BUCKET_COUNT; j++) {
                bucket_destroy(buckets[j]);
            }
            free(buckets);
            return;
        }
    }
    size_t index = 0;
    for (size_t i = 0; i < BUCKET_COUNT; i++) {
        bucket_t *bucket = buckets[i];
        for (size_t j = 0; j < bucket->size; j++) {
            array[index++] = bucket->elements[j];
        }
        bucket_destroy(bucket);
    }
    free(buckets);
}

int main() {
    int array[] = {5, 3, 1, 2, 4};
    size_t size = sizeof(array) / sizeof(array[0]);
    bucket_sort(array, size);
    for (size_t i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    return 0;
}