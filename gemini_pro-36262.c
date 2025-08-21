//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// A structure to represent a bucket
typedef struct Bucket {
    int *array;
    int size;
    int capacity;
} Bucket;

// A function to create a new bucket
Bucket* createBucket(int capacity) {
    Bucket* bucket = (Bucket*)malloc(sizeof(Bucket));
    bucket->array = (int*)malloc(sizeof(int) * capacity);
    bucket->size = 0;
    bucket->capacity = capacity;
    return bucket;
}

// A function to insert an element into a bucket
void insertIntoBucket(Bucket* bucket, int element) {
    if (bucket->size == bucket->capacity) {
        bucket->capacity *= 2;
        bucket->array = (int*)realloc(bucket->array, sizeof(int) * bucket->capacity);
    }
    bucket->array[bucket->size++] = element;
}

// A function to sort a bucket
void sortBucket(Bucket* bucket) {
    for (int i = 0; i < bucket->size - 1; i++) {
        for (int j = 0; j < bucket->size - i - 1; j++) {
            if (bucket->array[j] > bucket->array[j + 1]) {
                int temp = bucket->array[j];
                bucket->array[j] = bucket->array[j + 1];
                bucket->array[j + 1] = temp;
            }
        }
    }
}

// A function to bucket sort an array
void bucketSort(int *array, int size) {
    // Create an array of buckets
    Bucket** buckets = (Bucket**)malloc(sizeof(Bucket*) * size);
    for (int i = 0; i < size; i++) {
        buckets[i] = createBucket(size);
    }

    // Insert each element into its corresponding bucket
    for (int i = 0; i < size; i++) {
        int bucketIndex = array[i] / size;
        insertIntoBucket(buckets[bucketIndex], array[i]);
    }

    // Sort each bucket
    for (int i = 0; i < size; i++) {
        sortBucket(buckets[i]);
    }

    // Concatenate all the buckets into a single array
    int index = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < buckets[i]->size; j++) {
            array[index++] = buckets[i]->array[j];
        }
    }

    // Free the memory allocated to the buckets
    for (int i = 0; i < size; i++) {
        free(buckets[i]->array);
        free(buckets[i]);
    }
    free(buckets);
}

// A function to print an array
void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int array[] = {5, 3, 1, 7, 4, 1, 2, 8, 6};
    int size = sizeof(array) / sizeof(array[0]);

    printf("Unsorted array: ");
    printArray(array, size);

    bucketSort(array, size);

    printf("Sorted array: ");
    printArray(array, size);

    return 0;
}