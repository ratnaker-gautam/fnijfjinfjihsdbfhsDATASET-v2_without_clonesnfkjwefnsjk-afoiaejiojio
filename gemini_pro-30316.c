//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of elements in the array
#define MAX_SIZE 10000

// Define the maximum number of buckets
#define MAX_BUCKETS 10

// Create a function to sort the array using bucket sort
void bucketSort(int arr[], int n) {
    // Create an array of buckets
    int buckets[MAX_BUCKETS][MAX_SIZE];

    // Initialize all buckets to be empty
    for (int i = 0; i < MAX_BUCKETS; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            buckets[i][j] = 0;
        }
    }

    // Distribute the elements into the buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / MAX_BUCKETS;
        buckets[bucketIndex][arr[i] % MAX_BUCKETS]++;
    }

    // Sort each bucket
    for (int i = 0; i < MAX_BUCKETS; i++) {
        insertionSort(buckets[i], MAX_SIZE);
    }

    // Concatenate the buckets into the sorted array
    int index = 0;
    for (int i = 0; i < MAX_BUCKETS; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (buckets[i][j] > 0) {
                arr[index++] = buckets[i][j];
            }
        }
    }
}

// Create a function to sort an array using insertion sort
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

// Create a function to print the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");
}

// Create a function to generate a random array
int *generateRandomArray(int n) {
    int *arr = (int *)malloc(sizeof(int) * n);

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
    }

    return arr;
}

// Create a function to test the bucket sort algorithm
void testBucketSort(int n) {
    // Create a random array of size n
    int *arr = generateRandomArray(n);

    // Print the original array
    printf("Original array:\n");
    printArray(arr, n);

    // Sort the array using bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    printf("Sorted array:\n");
    printArray(arr, n);

    // Free the memory allocated for the array
    free(arr);
}

// Create a function to run the program
int main() {
    // Test the bucket sort algorithm for different values of n
    testBucketSort(100);
    testBucketSort(1000);
    testBucketSort(10000);

    return 0;
}