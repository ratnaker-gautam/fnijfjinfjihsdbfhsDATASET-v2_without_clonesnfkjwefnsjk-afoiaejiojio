//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_NUM 5

typedef struct bucket {
    int *nums;
    int size;
    int capacity;
} bucket_t;

bucket_t *bucket_new(int capacity) {
    bucket_t *bucket = malloc(sizeof(bucket_t));
    bucket->nums = malloc(sizeof(int) * capacity);
    bucket->size = 0;
    bucket->capacity = capacity;
    return bucket;
}

void bucket_free(bucket_t *bucket) {
    free(bucket->nums);
    free(bucket);
}

void bucket_add(bucket_t *bucket, int num) {
    if (bucket->size == bucket->capacity) {
        bucket->capacity *= 2;
        int *new_nums = realloc(bucket->nums, sizeof(int) * bucket->capacity);
        if (new_nums == NULL) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }
        bucket->nums = new_nums;
    }
    bucket->nums[bucket->size++] = num;
}

void bucket_sort(int *nums, int size) {
    bucket_t *buckets[BUCKET_NUM];
    for (int i = 0; i < BUCKET_NUM; i++) {
        buckets[i] = bucket_new(size);
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = nums[i] / BUCKET_NUM;
        bucket_add(buckets[bucket_index], nums[i]);
    }

    int index = 0;
    for (int i = 0; i < BUCKET_NUM; i++) {
        for (int j = 0; j < buckets[i]->size; j++) {
            nums[index++] = buckets[i]->nums[j];
        }
        bucket_free(buckets[i]);
    }
}

int main() {
    int nums[] = {3, 1, 4, 2, 5, 7, 6, 8, 9, 0};
    int size = sizeof(nums) / sizeof(nums[0]);

    printf("Unsorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    bucket_sort(nums, size);

    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    return 0;
}