//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void bucketSort(float arr[], int n);
void printArray(float arr[], int n);
void insertionSort(float arr[], int n);

// Main function
int main() {
    float arr[] = {0.42, 0.32, 0.24, 0.12, 0.20, 0.51, 0.75, 0.99, 0.5, 0.85};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original array:\n");
    printArray(arr, n);
    
    bucketSort(arr, n);
    
    printf("\nSorted array:\n");
    printArray(arr, n);
    
    return 0;
}

// Function to perform bucket sort
void bucketSort(float arr[], int n) {
    // Create n empty buckets
    float **buckets = (float **)malloc(n * sizeof(float *));
    int *bucketCount = (int *)malloc(n * sizeof(int));
    
    for (int i = 0; i < n; i++) {
        buckets[i] = (float *)malloc(n * sizeof(float));
        bucketCount[i] = 0;
    }
    
    // Distribute input array values into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(n * arr[i]);
        buckets[bucketIndex][bucketCount[bucketIndex]] = arr[i];
        bucketCount[bucketIndex]++;
    }
    
    // Sort each bucket and place back into original array
    int index = 0;
    for (int i = 0; i < n; i++) {
        if (bucketCount[i] > 0) {
            insertionSort(buckets[i], bucketCount[i]);
            for (int j = 0; j < bucketCount[i]; j++) {
                arr[index++] = buckets[i][j];
            }
        }
    }
    
    // Free allocated memory
    for (int i = 0; i < n; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketCount);
}

// Function to perform insertion sort (for individual buckets)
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

// Function to print an array
void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}