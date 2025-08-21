//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000
#define BUCKET_SIZE 10

int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucketSort(int arr[], int size) {
    int *buckets[BUCKET_SIZE];
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = malloc(MAX_SIZE * sizeof(int));
    }

    for (int i = 0; i < size; i++) {
        int bucketIndex = arr[i] / BUCKET_SIZE;
        int bucketPosition = randInt(0, MAX_SIZE - 1);
        int *bucket = buckets[bucketIndex];
        bucket[bucketPosition] = arr[i];
    }

    int sortedIndex = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        int *bucket = buckets[i];
        for (int j = 0; j < MAX_SIZE; j++) {
            if (bucket[j]!= -1) {
                arr[sortedIndex++] = bucket[j];
            }
        }
    }
}

int main() {
    int size = MAX_SIZE;
    int arr[MAX_SIZE];

    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = randInt(1, MAX_SIZE);
    }

    printf("Before sorting: \n");
    printArray(arr, size);

    bucketSort(arr, size);

    printf("After sorting: \n");
    printArray(arr, size);

    return 0;
}