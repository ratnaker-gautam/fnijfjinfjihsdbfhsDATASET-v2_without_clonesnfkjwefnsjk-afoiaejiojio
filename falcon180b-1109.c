//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000
#define MAX_VALUE 10000

int generateRandomArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_VALUE;
    }
    return 0;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucketSort(int arr[], int size) {
    int maxValue = MAX_VALUE;
    int numBuckets = maxValue / (MAX_SIZE - 1) + 1;
    int bucketSize = maxValue / numBuckets;

    int **buckets = (int **)malloc(numBuckets * sizeof(int *));
    for (int i = 0; i < numBuckets; i++) {
        buckets[i] = (int *)malloc(MAX_SIZE * sizeof(int));
    }

    for (int i = 0; i < size; i++) {
        int bucketIndex = arr[i] / bucketSize;
        int indexInBucket = 0;
        while (indexInBucket < MAX_SIZE && buckets[bucketIndex][indexInBucket]!= -1) {
            indexInBucket++;
        }
        buckets[bucketIndex][indexInBucket] = arr[i];
    }

    int index = 0;
    for (int i = 0; i < numBuckets; i++) {
        int j = 0;
        while (j < MAX_SIZE && buckets[i][j]!= -1) {
            arr[index++] = buckets[i][j++];
        }
        while (j < MAX_SIZE) {
            buckets[i][j++] = -1;
        }
    }

    for (int i = 0; i < numBuckets; i++) {
        free(buckets[i]);
    }
    free(buckets);
}

int main() {
    int arr[MAX_SIZE];
    int size = MAX_SIZE;

    generateRandomArray(arr, size);
    printf("Before sorting:\n");
    printArray(arr, size);

    bucketSort(arr, size);

    printf("After sorting:\n");
    printArray(arr, size);

    return 0;
}