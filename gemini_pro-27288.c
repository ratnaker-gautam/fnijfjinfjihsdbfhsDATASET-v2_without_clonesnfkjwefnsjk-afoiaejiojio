//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUCKETS 10
#define MAX_SLOTS 100

typedef struct bucket {
    int *arr;
    int size;
    int capacity;
} bucket;

bucket buckets[MAX_BUCKETS];

void insert(int num) {
    int bucket_index = num / MAX_BUCKETS;
    bucket *b = &buckets[bucket_index];

    if (b->size == b->capacity) {
        b->capacity *= 2;
        b->arr = realloc(b->arr, sizeof(int) * b->capacity);
    }

    b->arr[b->size++] = num;
}

void sort_buckets() {
    for (int i = 0; i < MAX_BUCKETS; i++) {
        bucket *b = &buckets[i];
        for (int j = 0; j < b->size - 1; j++) {
            for (int k = j + 1; k < b->size; k++) {
                if (b->arr[j] > b->arr[k]) {
                    int temp = b->arr[j];
                    b->arr[j] = b->arr[k];
                    b->arr[k] = temp;
                }
            }
        }
    }
}

void merge_buckets() {
    int arr[MAX_BUCKETS * MAX_SLOTS];
    int pos = 0;

    for (int i = 0; i < MAX_BUCKETS; i++) {
        bucket *b = &buckets[i];
        memcpy(&arr[pos], b->arr, sizeof(int) * b->size);
        pos += b->size;
    }

    memcpy(buckets[0].arr, arr, sizeof(int) * pos);
    buckets[0].size = pos;

    for (int i = 1; i < MAX_BUCKETS; i++) {
        buckets[i].size = 0;
    }
}

void print() {
    bucket *b = &buckets[0];
    for (int i = 0; i < b->size; i++) {
        printf("%d ", b->arr[i]);
    }
    printf("\n");
}

int main() {
    for (int i = 0; i < MAX_BUCKETS; i++) {
        buckets[i].arr = malloc(sizeof(int) * MAX_SLOTS);
        buckets[i].size = 0;
        buckets[i].capacity = MAX_SLOTS;
    }

    insert(98);
    insert(97);
    insert(96);
    insert(95);
    insert(94);
    insert(93);
    insert(92);
    insert(91);
    insert(90);
    insert(89);

    sort_buckets();
    merge_buckets();

    print();

    return 0;
}