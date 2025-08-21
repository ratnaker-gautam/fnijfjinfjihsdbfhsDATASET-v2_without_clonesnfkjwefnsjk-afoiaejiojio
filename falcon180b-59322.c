//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000
#define MAX_VALUE 10000

int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucket_sort(int arr[], int size) {
    int *buckets[MAX_VALUE];
    for (int i = 0; i < MAX_VALUE; i++) {
        buckets[i] = NULL;
    }

    for (int i = 0; i < size; i++) {
        int value = arr[i];
        int bucket_index = value % MAX_VALUE;
        if (buckets[bucket_index] == NULL) {
            buckets[bucket_index] = malloc(sizeof(int));
        }
        int *bucket = buckets[bucket_index];
        int *new_bucket = realloc(bucket, sizeof(int) * (1 + *(int*)bucket));
        new_bucket[0] = value;
        buckets[bucket_index] = new_bucket;
    }

    int index = 0;
    for (int i = 0; i < MAX_VALUE; i++) {
        int *bucket = buckets[i];
        if (bucket!= NULL) {
            for (int j = 0; j < *(int*)bucket; j++) {
                arr[index++] = *(int*)bucket;
            }
            free(bucket);
        }
    }
}

int main() {
    srand(time(NULL));

    int size = generate_random_number(1, MAX_SIZE);
    int arr[size];

    for (int i = 0; i < size; i++) {
        arr[i] = generate_random_number(1, MAX_VALUE);
    }

    print_array(arr, size);

    bucket_sort(arr, size);

    printf("Sorted array:\n");
    print_array(arr, size);

    return 0;
}