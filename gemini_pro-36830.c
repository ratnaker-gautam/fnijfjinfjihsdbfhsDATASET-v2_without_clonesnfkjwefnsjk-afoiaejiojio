//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_BUCKETS 10

typedef struct {
    int start;
    int end;
} bucket_range;

typedef struct {
    int *array;
    int size;
} bucket;

bucket buckets[NUM_BUCKETS];

void *bucket_sort(void *arg) {
    bucket_range *range = (bucket_range *)arg;

    int i, j;
    for (i = range->start; i < range->end; i++) {
        int bucket_index = buckets[i].size;
        buckets[i].array[bucket_index] = i;
        buckets[i].size++;
    }

    for (i = 0; i < NUM_BUCKETS; i++) {
        for (j = 0; j < buckets[i].size; j++) {
            printf("%d ", buckets[i].array[j]);
        }
    }

    return NULL;
}

int main() {
    int array[] = {10, 5, 8, 3, 1, 4, 9, 2, 7, 6};
    int size = sizeof(array) / sizeof(int);

    pthread_t threads[NUM_THREADS];

    int i;
    for (i = 0; i < NUM_BUCKETS; i++) {
        buckets[i].array = malloc(size * sizeof(int));
        buckets[i].size = 0;
    }

    int range_size = size / NUM_THREADS;

    for (i = 0; i < NUM_THREADS; i++) {
        bucket_range *range = malloc(sizeof(bucket_range));
        range->start = i * range_size;
        range->end = (i + 1) * range_size;

        pthread_create(&threads[i], NULL, bucket_sort, range);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}