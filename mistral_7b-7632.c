//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKET_SIZE 5

typedef struct {
    int count;
    int *data;
} Bucket;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int hash_func(int key, int bucket_size) {
    return key % bucket_size;
}

void bucket_sort(int arr[], int n) {
    Bucket *buckets = (Bucket *) calloc(BUCKET_SIZE, sizeof(Bucket));

    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i].count = 0;
        buckets[i].data = (int *) malloc(BUCKET_SIZE * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        int bucket_index = hash_func(arr[i], BUCKET_SIZE);
        buckets[bucket_index].data[buckets[bucket_index].count++] = arr[i];
    }

    for (int i = 0; i < BUCKET_SIZE; i++) {
        if (buckets[i].count == 0) continue;

        int start_index = i * BUCKET_SIZE;
        int end_index = start_index + buckets[i].count - 1;

        for (int j = 0; j < buckets[i].count - 1; j++) {
            for (int k = 0; k < buckets[i].count - j - 1; k++) {
                if (buckets[i].data[k] > buckets[i].data[k + 1]) {
                    swap(&buckets[i].data[k], &buckets[i].data[k + 1]);
                }
            }
        }

        for (int j = 0; j < buckets[i].count; j++) {
            arr[i * BUCKET_SIZE + j] = buckets[i].data[j];
        }
    }

    free(buckets);
}

int main() {
    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original Array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucket_sort(arr, n);

    printf("Sorted Array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}