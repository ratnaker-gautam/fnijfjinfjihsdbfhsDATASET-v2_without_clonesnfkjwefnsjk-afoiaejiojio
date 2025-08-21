//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

void bucketSort(int arr[], int size) {
    int max = arr[0];
    int min = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        } else if (arr[i] < min) {
            min = arr[i];
        }
    }

    int bucketSize = (max - min) / size + 1;
    int *buckets[size];

    for (int i = 0; i < size; i++) {
        buckets[i] = (int *)malloc(bucketSize * sizeof(int));
    }

    for (int i = 0; i < size; i++) {
        int bucketIndex = (arr[i] - min) / bucketSize;
        int *bucket = buckets[bucketIndex];
        int j = 0;
        while (j < bucketSize && bucket[j]!= 0) {
            j++;
        }
        bucket[j] = arr[i];
    }

    int index = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < bucketSize; j++) {
            if (buckets[i][j]!= 0) {
                arr[index++] = buckets[i][j];
            }
        }
    }

    for (int i = 0; i < size; i++) {
        free(buckets[i]);
    }
}

void generateRandomArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000000;
    }
}

int main() {
    int size = MAX_SIZE;
    int arr[MAX_SIZE];

    generateRandomArray(arr, size);

    printf("Before sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, size);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}