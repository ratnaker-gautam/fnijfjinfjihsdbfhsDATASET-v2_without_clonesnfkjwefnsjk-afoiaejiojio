//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 5
#define MAX_VALUE 100

void bucketSort(int* arr, int len) {
    int i, j, k;
    int buckets[BUCKET_SIZE][MAX_VALUE];
    int bucket_count[BUCKET_SIZE];

    // Initialize bucket_count[] to zero
    for (i = 0; i < BUCKET_SIZE; i++) {
        bucket_count[i] = 0;
    }

    // Distribute elements to appropriate buckets
    for (i = 0; i < len; i++) {
        int bucket_index = arr[i] / BUCKET_SIZE;
        buckets[bucket_index][bucket_count[bucket_index]++] = arr[i];
    }

    // Sort each bucket individually
    for (i = 0; i < BUCKET_SIZE; i++) {
        bubbleSort(buckets[i], bucket_count[i]);
    }

    // Concatenate buckets into one sorted array
    k = 0;
    for (i = 0; i < BUCKET_SIZE; i++) {
        for (j = 0; j < bucket_count[i]; j++) {
            arr[k++] = buckets[i][j];
        }
    }
}

void bubbleSort(int* arr, int len) {
    int i, j;
    for (i = 0; i < len - 1; i++) {
        for (j = 0; j < len - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int arr[] = {22, 11, 72, 57, 92, 38, 13, 64, 35, 77};
    int len = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, len);

    for (int i = 0; i < len; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}