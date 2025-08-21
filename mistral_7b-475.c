//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE(x) sizeof(x) / sizeof(x[0])

typedef struct Bucket {
    int capacity;
    int* bucket_array;
    int count;
} Bucket;

void bucket_sort(int* arr, int size, int bucket_count) {
    Bucket* buckets = malloc(sizeof(Bucket) * bucket_count);

    for (int i = 0; i < bucket_count; i++) {
        buckets[i].capacity = bucket_count;
        buckets[i].bucket_array = malloc(sizeof(int) * buckets[i].capacity);
        buckets[i].count = 0;
    }

    for (int i = 0; i < size; i++) {
        int index = arr[i] % bucket_count;
        buckets[index].bucket_array[buckets[index].count++] = arr[i];
    }

    for (int i = 0; i < bucket_count; i++) {
        int start = 0;
        int end = buckets[i].count - 1;

        for (int j = 0; j < end; j++) {
            for (int k = j + 1; k <= end; k++) {
                if (buckets[i].bucket_array[j] > buckets[i].bucket_array[k]) {
                    int temp = buckets[i].bucket_array[j];
                    buckets[i].bucket_array[j] = buckets[i].bucket_array[k];
                    buckets[i].bucket_array[k] = temp;
                }
            }
        }

        for (int j = 0; j < buckets[i].count; j++) {
            arr[i + (j * (size / bucket_count))] = buckets[i].bucket_array[j];
        }
    }

    for (int i = 0; i < bucket_count; i++) {
        free(buckets[i].bucket_array);
    }

    free(buckets);
}

void print_array(int* arr, int size) {
    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {34, 12, 45, 32, 7, 29, 67, 49};
    int size = ARRAY_SIZE(arr);
    int bucket_count = 5;

    printf("Unsorted Array: ");
    print_array(arr, size);

    bucket_sort(arr, size, bucket_count);

    printf("Sorted Array: ");
    print_array(arr, size);

    return 0;
}