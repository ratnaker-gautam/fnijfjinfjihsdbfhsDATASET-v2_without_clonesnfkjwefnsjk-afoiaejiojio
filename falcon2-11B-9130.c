//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUCKET_SIZE 100
#define MAX_ELEMENTS 1000

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bucketSort(int arr[], int size) {
    int *buckets[BUCKET_SIZE];
    int *bucketIndices[BUCKET_SIZE];
    int *bucketValues[BUCKET_SIZE];

    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (int*)malloc(size * sizeof(int));
        bucketIndices[i] = (int*)malloc(size * sizeof(int));
        bucketValues[i] = (int*)malloc(size * sizeof(int));
    }

    srand(time(0));

    for (int i = 0; i < size; i++) {
        int bucketIndex = rand() % BUCKET_SIZE;
        buckets[bucketIndex][i] = arr[i];
        bucketIndices[bucketIndex][i] = i;
        bucketValues[bucketIndex][i] = arr[i];
    }

    for (int i = 0; i < BUCKET_SIZE; i++) {
        for (int j = 0; j < size; j++) {
            if (bucketIndices[i][j]!= i) {
                swap(&arr[bucketIndices[i][j]], &arr[bucketIndices[i][j] + 1]);
                for (int k = 0; k < size; k++) {
                    bucketIndices[i][k] += 1;
                }
            }
        }
    }

    for (int i = 0; i < BUCKET_SIZE; i++) {
        for (int j = 0; j < size; j++) {
            if (bucketValues[i][j] > bucketValues[i][j + 1]) {
                swap(&bucketValues[i][j], &bucketValues[i][j + 1]);
                for (int k = 0; k < size; k++) {
                    bucketIndices[i][k] -= 1;
                }
            }
        }
    }

    for (int i = 0; i < size; i++) {
        arr[i] = bucketValues[i][0];
        bucketIndices[i][0] = i;
    }

    for (int i = 1; i < BUCKET_SIZE; i++) {
        for (int j = 0; j < size; j++) {
            arr[bucketIndices[i][j]] = bucketValues[i][j];
        }
    }

    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[MAX_ELEMENTS];
    int size = sizeof(arr) / sizeof(arr[0]);

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, size);

    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}