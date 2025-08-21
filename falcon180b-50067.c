//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MIN_VALUE 0
#define MAX_VALUE 1000000

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucketSort(int arr[], int size) {
    int bucketCount = size / 10;
    int* buckets[bucketCount];

    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = (int*) malloc(sizeof(int) * size);
    }

    for (int i = 0; i < size; i++) {
        int bucketIndex = arr[i] / (MAX_VALUE / bucketCount);
        buckets[bucketIndex][i % bucketCount] = arr[i];
    }

    for (int i = 0; i < bucketCount; i++) {
        insertionSort(buckets[i], size / bucketCount);
    }

    int index = 0;
    for (int i = 0; i < bucketCount; i++) {
        for (int j = 0; j < size / bucketCount; j++) {
            arr[index++] = buckets[i][j];
        }
    }

    for (int i = 0; i < bucketCount; i++) {
        free(buckets[i]);
    }
}

void insertionSort(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));

    int arr[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
    }

    printf("Before sorting:\n");
    printArray(arr, size);

    bucketSort(arr, size);

    printf("After sorting:\n");
    printArray(arr, size);

    return 0;
}