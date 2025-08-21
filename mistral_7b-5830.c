//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BUCKET_SIZE 5

typedef struct {
    int capacity;
    int *data;
} Bucket;

void bucketSort(int arr[], int n) {
    int i;
    Bucket *buckets = (Bucket *) malloc(BUCKET_SIZE * sizeof(Bucket));

    for (i = 0; i < BUCKET_SIZE; i++) {
        buckets[i].capacity = BUCKET_SIZE;
        buckets[i].data = (int *) calloc(BUCKET_SIZE, sizeof(int));
    }

    for (i = 0; i < n; i++) {
        int bucketIndex = arr[i] / BUCKET_SIZE;
        buckets[bucketIndex].data[arr[i] % BUCKET_SIZE]++;
    }

    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        for (int j = 0; j < BUCKET_SIZE; j++) {
            while (buckets[i].data[j]-- > 0) {
                arr[index++] = i * BUCKET_SIZE + j;
            }
        }
    }

    for (int i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i].data);
    }
    free(buckets);
}

int main() {
    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\nSorted array: \n");
    bucketSort(arr, n);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}