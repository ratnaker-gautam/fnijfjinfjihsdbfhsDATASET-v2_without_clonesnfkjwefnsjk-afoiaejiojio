//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BUCKETS 10
#define ARRAY_SIZE 50
#define MAX_VALUE 100.0

// Structure for a bucket
typedef struct Bucket {
    float* values;
    int size;
} Bucket;

// Function declarations
void bucketSort(float arr[], int n);
void initializeBuckets(Bucket buckets[], int numBuckets);
void insertIntoBucket(Bucket buckets[], float value);
void sortBucket(Bucket* bucket);
void freeBuckets(Bucket buckets[], int numBuckets);
void displayArray(float arr[], int n);
void fillArrayWithRandomNumbers(float arr[], int n, float maxValue);

int main() {
    float arr[ARRAY_SIZE];

    // Seed the random number generator
    srand(time(NULL));

    // Fill the array with random floating-point numbers
    fillArrayWithRandomNumbers(arr, ARRAY_SIZE, MAX_VALUE);

    printf("Original array:\n");
    displayArray(arr, ARRAY_SIZE);

    // Perform bucket sort
    bucketSort(arr, ARRAY_SIZE);

    printf("\nSorted array:\n");
    displayArray(arr, ARRAY_SIZE);

    return 0;
}

// Function to perform bucket sort
void bucketSort(float arr[], int n) {
    // Create buckets
    Bucket buckets[NUM_BUCKETS];
    initializeBuckets(buckets, NUM_BUCKETS);

    // Insert elements into buckets
    for (int i = 0; i < n; i++) {
        insertIntoBucket(buckets, arr[i]);
    }

    // Sort each individual bucket
    for (int i = 0; i < NUM_BUCKETS; i++) {
        if (buckets[i].size > 0) {
            sortBucket(&buckets[i]);
        }
    }

    // Concatenate sorted buckets back into the original array
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            arr[index++] = buckets[i].values[j];
        }
    }

    // Free allocated memory for buckets
    freeBuckets(buckets, NUM_BUCKETS);
}

// Function to initialize buckets
void initializeBuckets(Bucket buckets[], int numBuckets) {
    for (int i = 0; i < numBuckets; i++) {
        buckets[i].size = 0;
        buckets[i].values = (float*)malloc(sizeof(float) * ARRAY_SIZE); // Max possible size
    }
}

// Function to insert a value into the appropriate bucket
void insertIntoBucket(Bucket buckets[], float value) {
    int bucketIndex = (int)(value / (MAX_VALUE / NUM_BUCKETS));
    if (bucketIndex >= NUM_BUCKETS) {
        bucketIndex = NUM_BUCKETS - 1; // Push to the last bucket
    }
    buckets[bucketIndex].values[buckets[bucketIndex].size++] = value;
}

// Function to sort individual bucket using simple insertion sort
void sortBucket(Bucket* bucket) {
    for (int i = 1; i < bucket->size; i++) {
        float key = bucket->values[i];
        int j = i - 1;
        while (j >= 0 && bucket->values[j] > key) {
            bucket->values[j + 1] = bucket->values[j];
            j--;
        }
        bucket->values[j + 1] = key;
    }
}

// Function to free memory allocated for buckets
void freeBuckets(Bucket buckets[], int numBuckets) {
    for (int i = 0; i < numBuckets; i++) {
        free(buckets[i].values);
    }
}

// Function to display the elements of an array
void displayArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

// Function to fill array with random floating-point numbers
void fillArrayWithRandomNumbers(float arr[], int n, float maxValue) {
    for (int i = 0; i < n; i++) {
        arr[i] = ((float)rand() / RAND_MAX) * maxValue; // Scale to maxValue
    }
}