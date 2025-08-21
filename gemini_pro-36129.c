//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <assert.h>

typedef struct {
    int *array;
    int capacity;
    int size;
} Bucket;

Bucket* create_bucket(int capacity) {
    Bucket *bucket = malloc(sizeof(Bucket));
    if (bucket == NULL) {
        return NULL;
    }
    
    bucket->array = malloc(sizeof(int) * capacity);
    if (bucket->array == NULL) {
        free(bucket);
        return NULL;
    }
    
    bucket->capacity = capacity;
    bucket->size = 0;
    
    return bucket;
}

void free_bucket(Bucket *bucket) {
    free(bucket->array);
    free(bucket);
}

void insert_bucket(Bucket *bucket, int value) {
    if (bucket->size == bucket->capacity) {
        return;
    }
    
    bucket->array[bucket->size] = value;
    bucket->size++;
}

void merge_buckets(Bucket *destination, Bucket **buckets, int num_buckets) {
    int i, j;
    int index = 0;
    
    for (i = 0; i < num_buckets; i++) {
        for (j = 0; j < buckets[i]->size; j++) {
            destination->array[index] = buckets[i]->array[j];
            index++;
        }
    }
}

void bucket_sort(int *array, int size, int num_buckets) {
    Bucket **buckets;
    Bucket *merged_bucket;
    int i, j;
    float max_value = 0.0;
    float min_value = 0.0;
    
    for (i = 0; i < size; i++) {
        if (array[i] > max_value) {
            max_value = array[i];
        }
        if (array[i] < min_value) {
            min_value = array[i];
        }
    }
    
    buckets = malloc(sizeof(Bucket*) * num_buckets);
    if (buckets == NULL) {
        return;
    }
    
    for (i = 0; i < num_buckets; i++) {
        buckets[i] = create_bucket(size / num_buckets);
        if (buckets[i] == NULL) {
            for (j = 0; j < i; j++) {
                free_bucket(buckets[j]);
            }
            free(buckets);
            return;
        }
    }
    
    for (i = 0; i < size; i++) {
        int bucket_index = (int) (num_buckets * (array[i] - min_value) / (max_value - min_value));
        insert_bucket(buckets[bucket_index], array[i]);
    }
    
    merged_bucket = create_bucket(size);
    if (merged_bucket == NULL) {
        for (i = 0; i < num_buckets; i++) {
            free_bucket(buckets[i]);
        }
        free(buckets);
        return;
    }
    
    merge_buckets(merged_bucket, buckets, num_buckets);
    
    for (i = 0; i < size; i++) {
        array[i] = merged_bucket->array[i];
    }
    
    for (i = 0; i < num_buckets; i++) {
        free_bucket(buckets[i]);
    }
    free(buckets);
    free_bucket(merged_bucket);
}

int main() {
    int array[] = {10, 7, 8, 9, 1, 5};
    int size = sizeof(array) / sizeof(array[0]);
    
    bucket_sort(array, size, 5);
    
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    
    printf("\n");
    
    return 0;
}