//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUCKET_SIZE 10 // Define the number of buckets
#define ARRAY_SIZE 100 // Define the size of the array to sort
#define MAX_VALUE 100  // Define the maximum value for any element in the array

// Function to create the buckets
void bucketSort(float array[], int n) {
    // Create the buckets
    float **buckets = (float **)malloc(BUCKET_SIZE * sizeof(float *));
    int *bucketCounts = (int *)calloc(BUCKET_SIZE, sizeof(int));
    
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (float *)malloc(ARRAY_SIZE * sizeof(float));
    }

    // Place each array element in a bucket
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(array[i] * BUCKET_SIZE / MAX_VALUE);
        if (bucketIndex >= BUCKET_SIZE) {
            bucketIndex = BUCKET_SIZE - 1;
        }
        buckets[bucketIndex][bucketCounts[bucketIndex]++] = array[i];
    }

    // Sort each bucket and concatenating back to the array
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        // Sort the non-empty buckets using simple insertion sort
        for (int j = 1; j < bucketCounts[i]; j++) {
            float key = buckets[i][j];
            int k = j - 1;
            while (k >= 0 && buckets[i][k] > key) {
                buckets[i][k + 1] = buckets[i][k];
                k--;
            }
            buckets[i][k + 1] = key;
        }
        
        // Copy sorted bucket back to array
        for (int j = 0; j < bucketCounts[i]; j++) {
            array[index++] = buckets[i][j];
        }
    }

    // Free allocated memory
    for (int i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketCounts);
}

// Function to print the array
void printArray(float array[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%.2f ", array[i]);
    }
    printf("\n");
}

// Main function to drive the program
int main() {
    srand(time(NULL));  // Seed the random number generator

    float array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = ((float)rand() / RAND_MAX) * MAX_VALUE; // Generate random float values
    }

    printf("Unsorted array:\n");
    printArray(array, ARRAY_SIZE);

    bucketSort(array, ARRAY_SIZE);

    printf("Sorted array:\n");
    printArray(array, ARRAY_SIZE);

    return 0;
}