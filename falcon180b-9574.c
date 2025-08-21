//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000

typedef struct {
    int *data;
    int size;
} Bucket;

void createBuckets(Bucket *buckets, int numBuckets) {
    for (int i = 0; i < numBuckets; i++) {
        buckets[i].data = (int *) malloc(MAX_SIZE * sizeof(int));
        buckets[i].size = 0;
    }
}

void insertElement(Bucket *buckets, int numBuckets, int element) {
    int bucketIndex = element % numBuckets;
    int *bucketData = buckets[bucketIndex].data;
    int bucketSize = buckets[bucketIndex].size;
    int index = 0;

    while (index < bucketSize) {
        if (bucketData[index] == element) {
            return;
        }
        index++;
    }

    bucketData[bucketSize] = element;
    buckets[bucketIndex].size++;
}

void bucketSort(Bucket *buckets, int numBuckets) {
    int i, j;
    int *sortedData = (int *) malloc(MAX_SIZE * sizeof(int));
    int sortedSize = 0;

    for (i = 0; i < numBuckets; i++) {
        int *bucketData = buckets[i].data;
        int bucketSize = buckets[i].size;

        for (j = 0; j < bucketSize; j++) {
            sortedData[sortedSize++] = bucketData[j];
        }
    }

    for (i = 0; i < sortedSize; i++) {
        printf("%d ", sortedData[i]);
    }
}

void main() {
    Bucket buckets[10];
    int numBuckets = 10;
    int i;

    srand(time(NULL));

    createBuckets(buckets, numBuckets);

    for (i = 0; i < 100000; i++) {
        int element = rand() % MAX_SIZE;
        insertElement(buckets, numBuckets, element);
    }

    bucketSort(buckets, numBuckets);
}