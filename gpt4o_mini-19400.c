//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKET_COUNT 10

// Function to create a bucket
struct Bucket {
    int *array;
    int size;
    int capacity;
};

// Function to create a new bucket
struct Bucket* create_bucket(int capacity) {
    struct Bucket *bucket = malloc(sizeof(struct Bucket));
    bucket->array = malloc(capacity * sizeof(int));
    bucket->size = 0;
    bucket->capacity = capacity;
    return bucket;
}

// Function to add an element to the bucket
void add_to_bucket(struct Bucket *bucket, int value) {
    if (bucket->size < bucket->capacity) {
        bucket->array[bucket->size++] = value;
    } else { // Resize
        bucket->capacity *= 2;
        bucket->array = realloc(bucket->array, bucket->capacity * sizeof(int));
        bucket->array[bucket->size++] = value;
    }
}

// A simple comparison function to use with qsort
int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

// The bucket sort function
void bucket_sort(int *array, int size) {
    if (size <= 0) return;

    // Step 1: Create buckets
    struct Bucket **buckets = malloc(BUCKET_COUNT * sizeof(struct Bucket *));
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = create_bucket(10);
    }

    // Step 2: Place elements into buckets
    int max_value = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max_value)
            max_value = array[i];
    }

    // Calculate the range of each bucket
    float range = (float)(max_value + 1) / BUCKET_COUNT;

    for (int i = 0; i < size; i++) {
        int index = (int)(array[i] / range);
        if (index >= BUCKET_COUNT) index = BUCKET_COUNT - 1;
        add_to_bucket(buckets[index], array[i]);
    }

    // Step 3: Sort each bucket and concatenate the results
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (buckets[i]->size > 0) {
            qsort(buckets[i]->array, buckets[i]->size, sizeof(int), compare);
            for (int j = 0; j < buckets[i]->size; j++) {
                array[index++] = buckets[i]->array[j];
            }
        }
        
        // Free the bucket memory after use
        free(buckets[i]->array);
        free(buckets[i]);
    }
    
    // Free the array of buckets
    free(buckets);
}

// Main function to test the bucket sort implementation
int main() {
    int data[] = {54, 46, 83, 66, 95, 92, 43, 23, 70, 100, 1, 2, 3, 5, 4, 8, 7, 6, 9, 0};
    int size = sizeof(data) / sizeof(data[0]);

    printf("Original data:\n");
    for(int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    bucket_sort(data, size);

    printf("Sorted data:\n");
    for(int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}