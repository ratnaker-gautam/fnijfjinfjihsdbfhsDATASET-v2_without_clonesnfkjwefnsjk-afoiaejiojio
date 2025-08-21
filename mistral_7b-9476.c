//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUCKETS 10
#define BUCKET_SIZE 50

typedef struct {
    int top;
    int capacity;
    int *array;
} Bucket;

Bucket buckets[MAX_BUCKETS];

void initializeBuckets() {
    int i;
    for (i = 0; i < MAX_BUCKETS; i++) {
        buckets[i].top = -1;
        buckets[i].capacity = BUCKET_SIZE;
        buckets[i].array = (int *)malloc(BUCKET_SIZE * sizeof(int));
    }
}

int hashFunction(int key) {
    return key % MAX_BUCKETS;
}

void resizeBucket(int index) {
    Bucket newBucket;
    int i, oldSize = BUCKET_SIZE;

    newBucket.capacity = oldSize * 2;
    newBucket.array = (int *)realloc(buckets[index].array, newBucket.capacity * sizeof(int));

    for (i = 0; i < oldSize; i++) {
        if (buckets[index].array[i] != -1) {
            int hashIndex = hashFunction(buckets[index].array[i]);
            buckets[hashIndex].array[buckets[hashIndex].top++] = buckets[index].array[i];
        }
    }

    free(buckets[index].array);
    buckets[index].array = newBucket.array;
    buckets[index].capacity = newBucket.capacity;
}

void bucketSort(int *arr, int n) {
    int i;

    if (n <= 0) {
        return;
    }

    initializeBuckets();

    for (i = 0; i < n; i++) {
        int index = hashFunction(arr[i]);
        if (buckets[index].top >= BUCKET_SIZE) {
            resizeBucket(index);
        }
        buckets[index].array[buckets[index].top++] = arr[i];
    }

    for (i = 0; i < MAX_BUCKETS; i++) {
        if (buckets[i].top != -1) {
            int j;
            for (j = 0; j <= buckets[i].top; j++) {
                int index = hashFunction(arr[j]);
                arr[j] = buckets[index].array[buckets[index].top--];
            }
        }
    }
}

int main() {
    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (i = 0; i < MAX_BUCKETS; i++) {
        free(buckets[i].array);
    }

    return 0;
}