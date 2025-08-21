//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} Bucket;

void insertionSort(int *array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;

        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }

        array[j + 1] = key;
    }
}

void bucketSort(int *array, int size) {
    Bucket buckets[MAX_SIZE];

    // Create empty buckets
    for (int i = 0; i < MAX_SIZE; i++) {
        buckets[i].array = (int *) malloc(sizeof(int) * size);
        buckets[i].size = 0;
    }

    // Distribute elements into buckets
    for (int i = 0; i < size; i++) {
        int bucketIndex = array[i] / MAX_SIZE;
        buckets[bucketIndex].array[buckets[bucketIndex].size++] = array[i];
    }

    // Sort elements in each bucket
    for (int i = 0; i < MAX_SIZE; i++) {
        insertionSort(buckets[i].array, buckets[i].size);
    }

    // Concatenate buckets
    int index = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            array[index++] = buckets[i].array[j];
        }
    }

    // Free memory
    for (int i = 0; i < MAX_SIZE; i++) {
        free(buckets[i].array);
    }
}

void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");
}

int main() {
    int array[] = {4, 2, 1, 4, 6, 7, 9, 3, 5, 8};
    int size = sizeof(array) / sizeof(array[0]);

    bucketSort(array, size);

    printArray(array, size);

    return 0;
}