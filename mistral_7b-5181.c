//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ELEMENTS 1000
#define BUCKETS_COUNT 10

typedef struct {
    int capacity;
    int *bucket;
} Bucket;

void init_bucket(Bucket *bucket, int capacity) {
    bucket->capacity = capacity;
    bucket->bucket = calloc(capacity, sizeof(int));
}

void free_bucket(Bucket *bucket) {
    free(bucket->bucket);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int array[], int left, int right) {
    int pivot = array[right];
    int i = left;

    for (int j = left; j < right; j++) {
        if (array[j] <= pivot) {
            swap(&array[i], &array[j]);
            i++;
        }
    }

    swap(&array[i], &array[right]);
    return i;
}

void bucket_sort(int array[], int left, int right) {
    if (left >= right) {
        return;
    }

    int pivot_index = partition(array, left, right);
    int new_pivot_index = pivot_index + 1;

    Bucket *buckets = calloc(BUCKETS_COUNT, sizeof(Bucket));

    for (int i = 0; i < BUCKETS_COUNT; i++) {
        init_bucket(&buckets[i], MAX_ELEMENTS);
    }

    for (int i = left; i <= new_pivot_index; i++) {
        int bucket_index = (array[i] / (MAX_ELEMENTS / BUCKETS_COUNT)) % BUCKETS_COUNT;
        buckets[bucket_index].bucket[buckets[bucket_index].capacity++] = array[i];
    }

    for (int i = 0; i < BUCKETS_COUNT; i++) {
        int start = 0;
        int end = buckets[i].capacity - 1;
        for (int j = 0; j <= end; j += 2) {
            if (j < end && buckets[i].bucket[j] > buckets[i].bucket[j + 1]) {
                swap(&buckets[i].bucket[j], &buckets[i].bucket[j + 1]);
            }
        }

        for (int j = 0; j < buckets[i].capacity; j++) {
            array[left + j] = buckets[i].bucket[j];
        }
    }

    free_bucket(buckets);

    for (int i = 0; i < BUCKETS_COUNT; i++) {
        bucket_sort(array, left + buckets[i].capacity, right);
    }
}

int main() {
    int array[MAX_ELEMENTS];
    srand(time(NULL));

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        array[i] = rand() % 100;
    }

    printf("Unsorted array:\n");
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        printf("%d ", array[i]);
    }

    printf("\nSorted array using Bucket Sort:\n");
    bucket_sort(array, 0, MAX_ELEMENTS - 1);

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");

    return 0;
}