//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10
#define MAX 100.0

// Structure to represent a bucket
typedef struct {
    float *values;
    int size;
    int capacity;
} Bucket;

// Function to create a new bucket
Bucket *create_bucket(int capacity) {
    Bucket *bucket = (Bucket *)malloc(sizeof(Bucket));
    bucket->values = (float *)malloc(capacity * sizeof(float));
    bucket->size = 0;
    bucket->capacity = capacity;
    return bucket;
}

// Function to add a value to the bucket
void add_to_bucket(Bucket *bucket, float value) {
    if (bucket->size >= bucket->capacity) {
        bucket->capacity *= 2;
        bucket->values = (float *)realloc(bucket->values, bucket->capacity * sizeof(float));
    }
    bucket->values[bucket->size++] = value;
}

// Function to sort individual buckets
void insertion_sort(float *arr, int n) {
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucket_sort(float *arr, int n) {
    // Create buckets
    Bucket **buckets = (Bucket **)malloc(BUCKET_COUNT * sizeof(Bucket *));
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = create_bucket(10);
    }

    // Distribute the input array elements into buckets
    for (int i = 0; i < n; i++) {
        int bucket_index = (int)(arr[i] / (MAX / BUCKET_COUNT));
        add_to_bucket(buckets[bucket_index], arr[i]);
    }

    // Sort individual buckets and collect them into the output array
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (buckets[i]->size > 0) {
            insertion_sort(buckets[i]->values, buckets[i]->size);
            for (int j = 0; j < buckets[i]->size; j++) {
                arr[index++] = buckets[i]->values[j];
            }
        }
        free(buckets[i]->values);
        free(buckets[i]);
    }
    free(buckets);
}

// Main function to test the bucket sort
int main() {
    int n = 10;
    float arr[10] = {0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.22, 0.23, 0.68, 0.47};

    printf("Original array:\n");
    for (int i = 0; i < n; i++) {
        printf("%f ", arr[i]);
    }
    printf("\n");

    bucket_sort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%f ", arr[i]);
    }
    printf("\n");

    return 0;
}