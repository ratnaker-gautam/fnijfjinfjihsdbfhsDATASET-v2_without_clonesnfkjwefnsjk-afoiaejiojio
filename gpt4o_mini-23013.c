//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A function to perform insertion sort on an array
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    if (n <= 0) return; // Handle edge case for empty array
    
    // Step 1: Create 'n' empty buckets
    int **buckets = malloc(n * sizeof(int *));
    int *bucketSizes = malloc(n * sizeof(int));
    
    for (int i = 0; i < n; i++) {
        buckets[i] = malloc(n * sizeof(int));
        bucketSizes[i] = 0;
    }

    // Step 2: Assign numbers to buckets
    for (int i = 0; i < n; i++) {
        int index = arr[i] * n; // Index by scaling the value
        index /= 100; // Assuming the input values are in range 0 - 99
        if (index >= n) index = n - 1; // Handle the case where value hits boundary
        buckets[index][bucketSizes[index]++] = arr[i];
    }

    // Step 3: Sort individual buckets
    for (int i = 0; i < n; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i]);
        }
    }

    // Step 4: Concatenate the buckets into array
    int index = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < bucketSizes[i]; j++) {
            arr[index++] = buckets[i][j];
        }
    }

    // Free dynamically allocated memory
    for (int i = 0; i < n; i++)
        free(buckets[i]);
    free(buckets);
    free(bucketSizes);
}

// Function to print an array for testing
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Main function to drive the program
int main() {
    int arr[] = {29, 25, 3, 49, 9, 37, 21, 43};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: \n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array: \n");
    printArray(arr, n);

    return 0;
}