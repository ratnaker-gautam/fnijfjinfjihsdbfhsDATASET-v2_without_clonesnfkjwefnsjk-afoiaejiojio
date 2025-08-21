//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX 1000
#define INF 999999

typedef struct {
    int *arr;
    int size;
} Bucket;

void createBucket(Bucket *bucket) {
    bucket->arr = (int *)malloc(MAX * sizeof(int));
    bucket->size = 0;
}

void destroyBucket(Bucket *bucket) {
    free(bucket->arr);
    bucket->size = 0;
}

void insertBucket(Bucket *bucket, int value) {
    if (bucket->size == MAX) {
        printf("Bucket is full!\n");
        return;
    }
    bucket->arr[bucket->size++] = value;
}

void printBucket(Bucket *bucket) {
    int i;
    for (i = 0; i < bucket->size; i++) {
        printf("%d ", bucket->arr[i]);
    }
}

void bucketSort(int *arr, int size) {
    int range = INF, i;
    Bucket *bucket = (Bucket *)malloc(size * sizeof(Bucket));
    for (i = 0; i < size; i++) {
        createBucket(&bucket[i]);
    }
    for (i = 0; i < size; i++) {
        insertBucket(&bucket[arr[i] / range], arr[i]);
    }
    for (i = 0; i < size; i++) {
        int j;
        for (j = 0; j < bucket[i].size; j++) {
            arr[j] = bucket[i].arr[j];
        }
    }
    for (i = 0; i < size; i++) {
        destroyBucket(&bucket[i]);
    }
    free(bucket);
}

int main() {
    int arr[] = { 5, 2, 9, 5, 2, 3, 9, 8, 7, 1, 5 };
    int size = sizeof(arr) / sizeof(arr[0]);
    printf("Original array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    bucketSort(arr, size);
    printf("\nSorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}