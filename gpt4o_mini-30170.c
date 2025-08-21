//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BUCKET_SIZE 10

typedef struct Bucket {
    int *array;
    int count;
    int capacity;
} Bucket;

// Function prototypes
Bucket *create_bucket(int capacity);
void insert_into_bucket(Bucket *bucket, int value);
void sort_bucket(Bucket *bucket);
void free_bucket(Bucket *bucket);
void bucket_sort(int *array, int n);
void print_array(int *array, int n);

int main() {
    int data[] = {42, 32, 33, 52, 37, 47, 51, 61, 25, 12, 92, 33, 54, 78, 78};
    int n = sizeof(data) / sizeof(data[0]);

    printf("Original array: \n");
    print_array(data, n);

    bucket_sort(data, n);

    printf("\nSorted array: \n");
    print_array(data, n);
    return 0;
}

Bucket *create_bucket(int capacity) {
    Bucket *bucket = (Bucket *)malloc(sizeof(Bucket));
    bucket->capacity = capacity;
    bucket->count = 0;
    bucket->array = (int *)malloc(sizeof(int) * capacity);
    return bucket;
}

void insert_into_bucket(Bucket *bucket, int value) {
    if (bucket->count == bucket->capacity) {
        bucket->capacity *= 2;
        bucket->array = (int *)realloc(bucket->array, sizeof(int) * bucket->capacity);
    }
    bucket->array[bucket->count++] = value;
}

void sort_bucket(Bucket *bucket) {
    for (int i = 0; i < bucket->count - 1; i++) {
        for (int j = 0; j < bucket->count - i - 1; j++) {
            if (bucket->array[j] > bucket->array[j + 1]) {
                int temp = bucket->array[j];
                bucket->array[j] = bucket->array[j + 1];
                bucket->array[j + 1] = temp;
            }
        }
    }
}

void free_bucket(Bucket *bucket) {
    free(bucket->array);
    free(bucket);
}

void bucket_sort(int *array, int n) {
    if (n <= 0) return;

    int max_value = array[0];
    int min_value = array[0];

    // Find the range of the input values
    for (int i = 1; i < n; i++) {
        if (array[i] > max_value) max_value = array[i];
        if (array[i] < min_value) min_value = array[i];
    }

    int bucket_count = (max_value - min_value) / BUCKET_SIZE + 1;
    Bucket **buckets = (Bucket **)malloc(sizeof(Bucket *) * bucket_count);

    // Create the buckets
    for (int i = 0; i < bucket_count; i++) {
        buckets[i] = create_bucket(BUCKET_SIZE);
    }

    // Distribute input array values into buckets
    for (int i = 0; i < n; i++) {
        int bucket_index = (array[i] - min_value) / BUCKET_SIZE;
        insert_into_bucket(buckets[bucket_index], array[i]);
    }

    // Sort each bucket and gather the sorted values
    int index = 0;
    for (int i = 0; i < bucket_count; i++) {
        sort_bucket(buckets[i]);
        for (int j = 0; j < buckets[i]->count; j++) {
            array[index++] = buckets[i]->array[j];
        }
        free_bucket(buckets[i]);
    }
    free(buckets);
}

void print_array(int *array, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}