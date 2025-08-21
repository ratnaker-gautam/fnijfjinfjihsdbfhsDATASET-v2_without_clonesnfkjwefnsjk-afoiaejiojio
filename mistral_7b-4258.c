//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int bottom;
    int top;
    int count;
    int *data;
} Bucket;

int hashFunction(int key) {
    return (int)floor(pow(2.0, 3.0) * key / SIZE);
}

void createBucket(Bucket *bucketArray) {
    int i;
    for (i = 0; i < SIZE; i++) {
        bucketArray[i].bottom = i * (SIZE / 2);
        bucketArray[i].top = (i + 1) * (SIZE / 2);
        bucketArray[i].count = 0;
        bucketArray[i].data = (int *)calloc(SIZE / 2, sizeof(int));
    }
}

void insertIntoBucket(Bucket *bucketArray, int key) {
    int index = hashFunction(key);
    if (bucketArray[index].count < SIZE / 2) {
        bucketArray[index].data[bucketArray[index].count] = key;
        bucketArray[index].count++;
    } else {
        printf("Bucket Overflow!\n");
    }
}

void printBucketContents(Bucket *bucketArray) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (bucketArray[i].count > 0) {
            printf("Bucket %d contents:\n", i);
            int j;
            for (j = 0; j < bucketArray[i].count; j++) {
                printf("%d ", bucketArray[i].data[j]);
            }
            printf("\n");
        }
    }
}

void bucketSort(int *array, int size) {
    Bucket bucketArray[SIZE];
    createBucket(bucketArray);
    int i;
    for (i = 0; i < size; i++) {
        insertIntoBucket(bucketArray, array[i]);
    }
    int index, j;
    for (index = 0; index < SIZE; index++) {
        if (bucketArray[index].count > 0) {
            for (j = 0; j < bucketArray[index].count; j++) {
                int tempIndex = hashFunction(bucketArray[index].data[j]);
                array[index * (SIZE / 2) + j] = bucketArray[index].data[j];
            }
        }
    }
}

int main() {
    int array[] = {5, 1, 6, 3, 8, 4, 7, 2};
    int size = sizeof(array) / sizeof(array[0]);
    clock_t start = clock();
    bucketSort(array, size);
    clock_t end = clock();
    printf("Sorted array: ");
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\nTime taken: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    return 0;
}