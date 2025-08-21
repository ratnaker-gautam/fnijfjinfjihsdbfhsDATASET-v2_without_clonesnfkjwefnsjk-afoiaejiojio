//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_BUCKETS 10
#define MAX_NUM 1000
#define MAX_ELEMENTS_PER_BUCKET 100

typedef struct {
    int *data;
    int count;
} Bucket;

typedef struct {
    Bucket *buckets;
    int *array;
    int size;
} BucketSortArgs;

void initialize_buckets(Bucket *buckets) {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i].data = (int *)malloc(sizeof(int) * MAX_ELEMENTS_PER_BUCKET);
        buckets[i].count = 0;
    }
}

void cleanup_buckets(Bucket *buckets) {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        free(buckets[i].data);
    }
}

void *bucket_sort(void *args) {
    BucketSortArgs *bsa = (BucketSortArgs *)args;
    Bucket *buckets = bsa->buckets;
    int *array = bsa->array;
    int size = bsa->size;

    // Distributing the elements into buckets
    for (int i = 0; i < size; i++) {
        int index = array[i] * NUM_BUCKETS / (MAX_NUM + 1);
        if (buckets[index].count < MAX_ELEMENTS_PER_BUCKET) {
            buckets[index].data[buckets[index].count++] = array[i];
        }
    }

    // Sorting each bucket
    for (int i = 0; i < NUM_BUCKETS; i++) {
        if (buckets[i].count > 0) {
            qsort(buckets[i].data, buckets[i].count, sizeof(int), (int (*)(const void *, const void *))strcmp);
        }
    }

    return NULL;
}

void merge_buckets(Bucket *buckets, int *sorted_array, int total_count) {
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < buckets[i].count; j++) {
            sorted_array[index++] = buckets[i].data[j];
        }
    }
}

int main() {
    pthread_t threads[NUM_BUCKETS];
    Bucket buckets[NUM_BUCKETS];
    BucketSortArgs bsa;

    int array[MAX_NUM];
    int sorted_array[MAX_NUM];
    int size = 0;

    // Generate random numbers and fill the array
    srand(time(NULL));
    for (int i = 0; i < MAX_NUM; i++) {
        array[i] = rand() % MAX_NUM;
        size++;
    }

    initialize_buckets(buckets);
    bsa.buckets = buckets;
    bsa.array = array;
    bsa.size = size;

    // Create threads to perform bucket sort
    for (int i = 0; i < NUM_BUCKETS; i++) {
        pthread_create(&threads[i], NULL, bucket_sort, &bsa);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_BUCKETS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Merge sorted buckets into final array
    merge_buckets(buckets, sorted_array, size);

    // Cleanup buckets
    cleanup_buckets(buckets);

    // Output the sorted array
    printf("Sorted Array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", sorted_array[i]);
    }
    printf("\n");

    return 0;
}