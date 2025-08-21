//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM 1000
#define BUCKET_COUNT 10

typedef struct Bucket {
    int *array;
    int size;
} Bucket;

void initBuckets(Bucket* buckets) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i].array = (int*)malloc(MAX_NUM * sizeof(int));
        buckets[i].size = 0;
    }
}

void freeBuckets(Bucket* buckets) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i].array);
    }
}

int getBucketIndex(int number) {
    return number / (MAX_NUM / BUCKET_COUNT);
}

// A simple insertion sort for sorting individual buckets
void bucketSortInsertionSort(Bucket* bucket) {
    for (int i = 1; i < bucket->size; i++) {
        int key = bucket->array[i];
        int j = i - 1;
        while (j >= 0 && bucket->array[j] > key) {
            bucket->array[j + 1] = bucket->array[j];
            j--;
        }
        bucket->array[j + 1] = key;
    }
}

// Main Bucket Sort function
void bucketSort(int* array, int n) {
    Bucket buckets[BUCKET_COUNT];
    initBuckets(buckets);

    // Placing elements into the appropriate buckets
    for (int i = 0; i < n; i++) {
        int index = getBucketIndex(array[i]);
        buckets[index].array[buckets[index].size++] = array[i];
    }

    // Sort each bucket
    for (int i = 0; i < BUCKET_COUNT; i++) {
        bucketSortInsertionSort(&buckets[i]);
    }

    // Merging the sorted buckets back into the original array
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            array[index++] = buckets[i].array[j];
        }
    }

    freeBuckets(buckets);
}

void printArray(int* array, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    // The world has crumbled into a twisted wasteland, full of madness and chaos.
    // Survivors in this post-apocalyptic realm are in a race against time to gather resources,
    // including sorting their supplies of rationing food.

    // Let's say we found an old cache of numbers, representing our precious rations.
    int rations[] = {3, 67, 22, 5, 9, 200, 50, 666, 999, 432, 123, 33, 451};
    int size = sizeof(rations) / sizeof(rations[0]);

    printf("Rations before sorting:\n");
    printArray(rations, size);

    bucketSort(rations, size);

    printf("Rations after survival sorting:\n");
    printArray(rations, size);

    return 0;
}