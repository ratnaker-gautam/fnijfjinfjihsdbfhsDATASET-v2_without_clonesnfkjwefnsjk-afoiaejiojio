//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bucket_sort(int arr[], int size) {
    int bucket_size = MAX_SIZE / size;
    int* buckets[MAX_SIZE];

    for (int i = 0; i < size; i++) {
        buckets[arr[i] / bucket_size] = malloc(bucket_size * sizeof(int));
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = arr[i] / bucket_size;
        int bucket_idx = 0;
        if (buckets[bucket_index]) {
            for (int j = 0; j < bucket_size; j++) {
                if (arr[i] == buckets[bucket_index][j]) {
                    swap(&arr[i], &arr[j]);
                    break;
                }
            }
        } else {
            buckets[bucket_index] = malloc(bucket_size * sizeof(int));
            buckets[bucket_index][0] = arr[i];
        }
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = arr[i] / bucket_size;
        if (buckets[bucket_index]) {
            for (int j = 0; j < bucket_size; j++) {
                if (arr[i] == buckets[bucket_index][j]) {
                    swap(&arr[i], &arr[j]);
                    break;
                }
            }
        }
    }

    for (int i = 0; i < size; i++) {
        free(buckets[arr[i] / bucket_size]);
    }
}

int main() {
    srand(time(NULL));

    int arr[MAX_SIZE] = {0};
    int size = MAX_SIZE;

    for (int i = 0; i < size; i++) {
        arr[i] = rand_int(1, size * 10);
    }

    printf("Before sorting:\n");
    print_array(arr, size);

    bucket_sort(arr, size);

    printf("After sorting:\n");
    print_array(arr, size);

    return 0;
}