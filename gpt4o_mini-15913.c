//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 10

// Function to get the maximum value in an array
int getMax(float arr[], int n) {
    float max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Insertion Sort to sort individual buckets
void insertionSort(float arr[], int n) {
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Recursive function to sort buckets
void recursiveBucketSort(float arr[], int n, int max) {
    if (n <= 0) return;

    // Create buckets
    float** buckets = (float**)malloc(BUCKET_SIZE * sizeof(float*));
    int* bucketCount = (int*)malloc(BUCKET_SIZE * sizeof(int));
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (float*)malloc(n * sizeof(float));
        bucketCount[i] = 0;
    }

    // Distribute input array values into buckets
    for (int i = 0; i < n; i++) {
        int index = (BUCKET_SIZE * arr[i]) / (max + 1);
        buckets[index][bucketCount[index]++] = arr[i];
    }

    // Recursively sort each bucket and merge
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        if (bucketCount[i] > 0) {
            recursiveBucketSort(buckets[i], bucketCount[i], getMax(buckets[i], bucketCount[i])); // Sort non-empty buckets
            for (int j = 0; j < bucketCount[i]; j++) {
                arr[index++] = buckets[i][j]; // Merge sorted buckets
            }
        }
        free(buckets[i]); // Free the bucket memory
    }
    free(buckets);
    free(bucketCount);
}

// Main function to perform Bucket Sort
void bucketSort(float arr[], int n) {
    if (n == 0) return;
    int max = getMax(arr, n);
    recursiveBucketSort(arr, n, max);
}

// Function to print an array
void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

// Example of creating a random array
void generateRandomArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = ((float)rand() / (float)(RAND_MAX)) * 100; // Generate random float between 0 and 100
    }
}

// Driver code
int main() {
    int n = 20;
    float arr[20];
    generateRandomArray(arr, n);
    
    printf("Original array:\n");
    printArray(arr, n);
    
    bucketSort(arr, n);
    
    printf("Sorted array:\n");
    printArray(arr, n);
    
    return 0;
}