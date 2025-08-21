//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 10

// Function to sort individual buckets using simple insertion sort
void insertionSort(float arr[], int n) {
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

// Function to perform Bucket Sort
void bucketSort(float arr[], int n) {
    if (n <= 0) return;

    // Step 1: Create n empty buckets
    float** buckets = (float**)malloc(BUCKET_SIZE * sizeof(float*));
    int* bucketCounts = (int*)malloc(BUCKET_SIZE * sizeof(int));

    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (float*)malloc(n * sizeof(float));
        bucketCounts[i] = 0;
    }

    // Step 2: Distribute the array elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(arr[i] * BUCKET_SIZE);
        
        // Avoiding overflow
        if (bucketIndex >= BUCKET_SIZE) {
            bucketIndex = BUCKET_SIZE - 1;
        }
        
        buckets[bucketIndex][bucketCounts[bucketIndex]] = arr[i];
        bucketCounts[bucketIndex]++;
    }

    // Step 3: Sort individual buckets and concatenate
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        if (bucketCounts[i] > 0) {
            insertionSort(buckets[i], bucketCounts[i]);
            for (int j = 0; j < bucketCounts[i]; j++) {
                arr[index++] = buckets[i][j];
            }
        }
    }

    // Free allocated memory
    for (int i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketCounts);
}

// Helper function to print an array
void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%f ", arr[i]);
    }
    printf("\n");
}

// Main program to demonstrate bucket sort
int main() {
    float arr[] = {0.897, 0.565, 0.656, 0.123, 0.665, 0.432, 0.898, 0.243, 0.987, 0.879};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original array: \n");
    printArray(arr, n);
    
    bucketSort(arr, n);
    
    printf("Sorted array: \n");
    printArray(arr, n);
    
    return 0;
}