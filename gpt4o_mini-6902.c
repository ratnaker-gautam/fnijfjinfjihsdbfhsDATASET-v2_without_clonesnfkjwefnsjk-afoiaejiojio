//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_STRING_LENGTH 100
#define BUCKET_SIZE 10

// A structure to represent a bucket
typedef struct Bucket {
    int *array;
    int count;
} Bucket;

// Function to create a new bucket
Bucket* createBucket() {
    Bucket *bucket = malloc(sizeof(Bucket));
    bucket->array = malloc(BUCKET_SIZE * sizeof(int));
    bucket->count = 0;
    return bucket;
}

// Function to free memory allocated for a bucket
void freeBucket(Bucket *bucket) {
    free(bucket->array);
    free(bucket);
}

// Function to insert an element into a bucket
void insertIntoBucket(Bucket *bucket, int value) {
    if (bucket->count >= BUCKET_SIZE) {
        // Resize bucket if necessary
        bucket->array = realloc(bucket->array, sizeof(int) * (bucket->count + 1));
        bucket->array[bucket->count++] = value;
    } else {
        bucket->array[bucket->count++] = value;
    }
}

// Comparison function for qsort
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

// Function to perform bucket sort
void bucketSort(int *array, int n) {
    int i, j;
    int maxVal = array[0];
    
    // Find the maximum value in the array
    for (i = 1; i < n; i++) {
        if (array[i] > maxVal) {
            maxVal = array[i];
        }
    }

    // Create buckets
    Bucket **buckets = malloc((maxVal + 1) * sizeof(Bucket*));
    for (i = 0; i <= maxVal; i++) {
        buckets[i] = createBucket();
    }

    // Distribute the elements into buckets
    for (i = 0; i < n; i++) {
        insertIntoBucket(buckets[array[i]], array[i]);
    }

    // Sort individual buckets and collect sorted elements
    int index = 0;
    for (i = 0; i <= maxVal; i++) {
        if (buckets[i]->count > 0) {
            qsort(buckets[i]->array, buckets[i]->count, sizeof(int), compare);
            for (j = 0; j < buckets[i]->count; j++) {
                array[index++] = buckets[i]->array[j];
            }
        }
    }

    // Free memory allocated for buckets
    for (i = 0; i <= maxVal; i++) {
        freeBucket(buckets[i]);
    }
    free(buckets);
}

// Function to print an array
void printArray(int *array, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Main function: Entry point of the program
int main() {
    int array[] = {5, 3, 2, 8, 6, 4, 7, 1, 9, 0};
    int n = sizeof(array) / sizeof(array[0]);

    printf("Original array:\n");
    printArray(array, n);

    // Call bucket sort
    bucketSort(array, n);

    printf("Sorted array:\n");
    printArray(array, n);

    return 0;
}