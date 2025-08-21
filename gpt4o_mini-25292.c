//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

// Function to create a bucket array
int** createBuckets(int numBuckets) {
    int **buckets = malloc(numBuckets * sizeof(int *));
    for (int i = 0; i < numBuckets; i++) {
        buckets[i] = malloc(0);  // Initialize empty bucket
    }
    return buckets;
}

// Function to insert an element into a bucket
void insertBucket(int** buckets, int bucketIndex, int value, int* bucketSizes) {
    bucketSizes[bucketIndex]++;
    buckets[bucketIndex] = realloc(buckets[bucketIndex], bucketSizes[bucketIndex] * sizeof(int));
    buckets[bucketIndex][bucketSizes[bucketIndex] - 1] = value;
}

// Function to perform insertion sort on a single bucket
void insertionSort(int* bucket, int size) {
    for (int i = 1; i < size; i++) {
        int key = bucket[i];
        int j = i - 1;
        while (j >= 0 && bucket[j] > key) {
            bucket[j + 1] = bucket[j];
            j--;
        }
        bucket[j + 1] = key;
    }
}

// Bucket sort function
void bucketSort(int* array, int arraySize, int numBuckets) {
    if (arraySize <= 0) return;

    // Create an array of buckets
    int bucketSizes[numBuckets];
    int** buckets = createBuckets(numBuckets);
    
    // Initialize bucket sizes to zero
    for (int i = 0; i < numBuckets; i++) {
        bucketSizes[i] = 0;
    }

    // Determine the range of the values in the input array
    int maxVal = array[0], minVal = array[0];
    for (int i = 1; i < arraySize; i++) {
        if (array[i] > maxVal) maxVal = array[i];
        if (array[i] < minVal) minVal = array[i];
    }

    // Determine the range for each bucket
    double interval = (double)(maxVal - minVal + 1) / numBuckets;

    // Distribute input array elements into buckets
    for (int i = 0; i < arraySize; i++) {
        int bucketIndex = (array[i] - minVal) / interval;
        if (bucketIndex >= numBuckets) bucketIndex = numBuckets - 1; // Handle edge case
        insertBucket(buckets, bucketIndex, array[i], bucketSizes);
    }

    // Sort each bucket and gather the results
    int index = 0;
    for (int i = 0; i < numBuckets; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]);
            for (int j = 0; j < bucketSizes[i]; j++) {
                array[index++] = buckets[i][j];
            }
        }
        // Free the memory allocated for this bucket
        free(buckets[i]);
    }

    // Free the main buckets array
    free(buckets);
}

int main() {
    int array[] = {54, 46, 83, 66, 95, 92, 43, 75, 8, 23, 21};
    int arraySize = sizeof(array) / sizeof(array[0]);
    int numBuckets = 5;

    printf("Original array: ");
    for (int i = 0; i < arraySize; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Perform bucket sort
    bucketSort(array, arraySize, numBuckets);

    printf("Sorted array: ");
    for (int i = 0; i < arraySize; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}