//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_RANGE 1000000

int generateRandomNumber() {
    return rand() % MAX_RANGE;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucketSort(int arr[], int size) {
    int bucketCount = MAX_RANGE / (MAX_SIZE / size) + 1;
    int *buckets[bucketCount];

    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = (int *)malloc(sizeof(int) * size);
    }

    for (int i = 0; i < size; i++) {
        int bucketIndex = generateRandomNumber() / (MAX_RANGE / bucketCount);
        buckets[bucketIndex][i % size] = arr[i];
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < bucketCount; j++) {
            if (buckets[j][i % size]!= -1) {
                arr[i] = buckets[j][i % size];
                buckets[j][i % size] = -1;
                break;
            }
        }
    }

    for (int i = 0; i < bucketCount; i++) {
        free(buckets[i]);
    }
}

int main() {
    srand(time(NULL));

    int size = MAX_SIZE;
    int arr[size];

    for (int i = 0; i < size; i++) {
        arr[i] = generateRandomNumber();
    }

    printArray(arr, size);

    bucketSort(arr, size);

    printArray(arr, size);

    return 0;
}