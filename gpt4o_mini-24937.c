//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: standalone
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_NUMBERS 100 // Maximum numbers to sort
#define BUCKET_COUNT 10 // Number of buckets

// Function to perform bucket sort
void bucketSort(float arr[], int n) {
    // Create an array of buckets
    int i, j;
    float **buckets = malloc(BUCKET_COUNT * sizeof(float *));
    int *bucketSizes = malloc(BUCKET_COUNT * sizeof(int));
    
    for (i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = malloc(n * sizeof(float));
        bucketSizes[i] = 0;
    }

    // Distributing input array values into buckets
    for (i = 0; i < n; i++) {
        int bucketIndex = (int)(BUCKET_COUNT * arr[i]); // Find appropriate bucket
        if (bucketIndex >= BUCKET_COUNT) {
            bucketIndex = BUCKET_COUNT - 1; // Handle edge case
        }
        buckets[bucketIndex][bucketSizes[bucketIndex]++] = arr[i];
    }

    // Sorting individual buckets and concatenating them
    int index = 0;
    for (i = 0; i < BUCKET_COUNT; i++) {
        // Sorting the individual bucket using bubble sort
        for (j = 0; j < bucketSizes[i] - 1; j++) {
            for (int k = 0; k < bucketSizes[i] - j - 1; k++) {
                if (buckets[i][k] > buckets[i][k + 1]) {
                    float temp = buckets[i][k];
                    buckets[i][k] = buckets[i][k + 1];
                    buckets[i][k + 1] = temp;
                }
            }
        }
        // Placing sorted elements back into original array
        for (j = 0; j < bucketSizes[i]; j++) {
            arr[index++] = buckets[i][j];
        }
    }

    // Free allocated memory
    for (i = 0; i < BUCKET_COUNT; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

// Function to generate random floating point numbers
void generateRandomNumbers(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (float)rand() / RAND_MAX; // Random number between 0 and 1
    }
}

// Function to print the sorted array
void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%f ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    float arr[MAX_NUMBERS];
    
    // Generate random numbers
    generateRandomNumbers(arr, MAX_NUMBERS);

    printf("Unsorted array:\n");
    printArray(arr, MAX_NUMBERS);

    // Apply bucket sort
    bucketSort(arr, MAX_NUMBERS);

    printf("Sorted array:\n");
    printArray(arr, MAX_NUMBERS);

    return 0;
}