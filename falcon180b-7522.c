//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to implement bucket sort
void bucketSort(int arr[], int n) {
    int bucket[MAX_SIZE];
    int i, j;

    // Initialize all buckets to empty
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = 0;
    }

    // Traverse through all array elements
    for (i = 0; i < n; i++) {
        // Calculate the index of the bucket
        int index = arr[i] * MAX_SIZE / (n - 1);

        // Insert the element into the bucket
        bucket[index]++;
    }

    // Modify the array elements to store the final position
    for (i = 0; i < n; i++) {
        int index = arr[i] * MAX_SIZE / (n - 1);
        arr[i] = bucket[index] - 1;
        bucket[index]--;
    }

    // Sort the array using insertion sort
    for (i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");
}

// Main function
int main() {
    int arr[] = { 3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}