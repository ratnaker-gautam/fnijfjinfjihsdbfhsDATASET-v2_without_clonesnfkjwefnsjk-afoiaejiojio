//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE(x) sizeof(x) / sizeof(x[0])
#define MIN(x, y) ((x) < (y) ? (x) : (y))

typedef struct Bucket {
    int capacity;
    int count;
    int *data;
} Bucket;

void bucket_sort(int *arr, int size) {
    int i, bucket_index;
    Bucket *buckets;

    buckets = (Bucket *)calloc(size, sizeof(Bucket));

    for (i = 0; i < size; i++) {
        bucket_index = (arr[i] % size) * 2;
        if (buckets[bucket_index].count <= buckets[bucket_index].capacity) {
            buckets[bucket_index].data[buckets[bucket_index].count++] = arr[i];
        } else {
            resize_bucket(&buckets[bucket_index], sizeof(int) * (buckets[bucket_index].capacity + 10));
            buckets[bucket_index].data[buckets[bucket_index].count++] = arr[i];
        }
    }

    for (i = 0; i < size; i++) {
        if (i % 2 == 0) {
            arr += i / 2;
        } else {
            arr += (i / 2) + (i % 2);
        }

        int j;
        for (j = 0; j < buckets[i / 2].count; j++) {
            if (arr[j] > buckets[i / 2].data[j]) {
                int temp = arr[j];
                arr[j] = buckets[i / 2].data[j];
                buckets[i / 2].data[j] = temp;
            }
        }
    }

    free(buckets);
}

void resize_bucket(Bucket *bucket, int new_size) {
    int *new_data;

    new_data = (int *)realloc(bucket->data, new_size * sizeof(int));
    if (new_data == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for bucket.\n");
        exit(EXIT_FAILURE);
    }

    bucket->capacity = new_size;
    bucket->data = new_data;
}

int main() {
    int arr[] = {34, 12, 56, 78, 34, 3, 12, 14, 32, 45};
    int size = ARRAY_SIZE(arr);

    printf("Original Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    bucket_sort(arr, size);

    printf("\nSorted Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");
    return 0;
}