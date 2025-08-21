//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>

// paranoia definitions
#define PARANOIA

#ifdef PARANOIA
#define paranoid_assert(assertion, error_msg)  do { \
                          if(!(assertion)) { \
                              fprintf(stderr, "Paranoia: %s at %s:%u\n", (error_msg), __FILE__, __LINE__); \
                              exit(EXIT_FAILURE); \
                          } \
                          } while(0)
#else
#define paranoid_assert(assertion, error_msg)
#endif

// bucket sort implementation
typedef struct Bucket {
    int *elements;
    int size;
    int capacity;
} Bucket;

Bucket *create_bucket(int capacity) {
    Bucket *bucket = malloc(sizeof(Bucket));
    if (!bucket) {
        perror("malloc() failed");
        exit(EXIT_FAILURE);
    }
    bucket->elements = malloc(sizeof(int) * capacity);
    if (!bucket->elements) {
        perror("malloc() failed");
        exit(EXIT_FAILURE);
    }
    bucket->size = 0;
    bucket->capacity = capacity;
    return bucket;
}

void destroy_bucket(Bucket *bucket) {
    free(bucket->elements);
    free(bucket);
}

void insert_into_bucket(Bucket *bucket, int element) {
    if (bucket->size == bucket->capacity) {
        bucket->capacity *= 2;
        bucket->elements = realloc(bucket->elements, sizeof(int) * bucket->capacity);
        if (!bucket->elements) {
            perror("realloc() failed");
            exit(EXIT_FAILURE);
        }
    }
    bucket->elements[bucket->size++] = element;
}

void sort_bucket(Bucket *bucket) {
    for (int i = 0; i < bucket->size - 1; i++) {
        for (int j = i + 1; j < bucket->size; j++) {
            if (bucket->elements[i] > bucket->elements[j]) {
                int temp = bucket->elements[i];
                bucket->elements[i] = bucket->elements[j];
                bucket->elements[j] = temp;
            }
        }
    }
}

void bucket_sort(int *array, int size) {
    // find the minimum and maximum elements in the array
    int min = INT_MAX, max = INT_MIN;
    for (int i = 0; i < size; i++) {
        paranoid_assert(array[i] >= 0, "Array elements must be non-negative");
        if (array[i] < min)
            min = array[i];
        if (array[i] > max)
            max = array[i];
    }

    // create a bucket for each range of elements
    int bucket_count = max - min + 1;
    Bucket **buckets = malloc(sizeof(Bucket *) * bucket_count);
    if (!buckets) {
        perror("malloc() failed");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < bucket_count; i++) {
        buckets[i] = create_bucket(size);
    }

    // distribute the elements into the buckets
    for (int i = 0; i < size; i++) {
        insert_into_bucket(buckets[array[i] - min], array[i]);
    }

    // sort the elements in each bucket
    for (int i = 0; i < bucket_count; i++) {
        sort_bucket(buckets[i]);
    }

    // concatenate the elements from the buckets back into the array
    int index = 0;
    for (int i = 0; i < bucket_count; i++) {
        for (int j = 0; j < buckets[i]->size; j++) {
            array[index++] = buckets[i]->elements[j];
        }
        destroy_bucket(buckets[i]);
    }
    free(buckets);
}

int main() {
    int array[] = {3, 1, 4, 2, 5};
    int size = sizeof(array) / sizeof(array[0]);
    bucket_sort(array, size);
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    return 0;
}