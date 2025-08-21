//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int count;
} Bucket;

void initializeBuckets(Bucket buckets[], int numBuckets) {
    for (int i = 0; i < numBuckets; i++) {
        buckets[i].data = -1;
        buckets[i].count = 0;
    }
}

void insertElement(Bucket buckets[], int numBuckets, int data) {
    int index = data % numBuckets;
    buckets[index].data = data;
    buckets[index].count++;
}

void printBuckets(Bucket buckets[], int numBuckets) {
    for (int i = 0; i < numBuckets; i++) {
        if (buckets[i].data!= -1) {
            printf("Bucket %d: ", i);
            for (int j = 0; j < buckets[i].count; j++) {
                printf("%d ", buckets[i].data);
            }
            printf("\n");
        }
    }
}

void bucketSort(int arr[], int numElements, int numBuckets) {
    Bucket buckets[MAX_SIZE];
    initializeBuckets(buckets, numBuckets);

    for (int i = 0; i < numElements; i++) {
        insertElement(buckets, numBuckets, arr[i]);
    }

    int index = 0;
    for (int i = 0; i < numBuckets; i++) {
        if (buckets[i].data!= -1) {
            for (int j = 0; j < buckets[i].count; j++) {
                arr[index++] = buckets[i].data;
            }
        }
    }
}

int main() {
    int numElements = 10;
    int numBuckets = 5;
    int arr[MAX_SIZE];

    for (int i = 0; i < numElements; i++) {
        arr[i] = rand() % 100;
    }

    printf("Before sorting:\n");
    for (int i = 0; i < numElements; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, numElements, numBuckets);

    printf("After sorting:\n");
    for (int i = 0; i < numElements; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}