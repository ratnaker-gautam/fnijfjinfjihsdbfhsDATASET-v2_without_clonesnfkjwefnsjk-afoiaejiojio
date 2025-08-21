//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    int i, j;
    int bucket[MAX_SIZE];

    // Create empty buckets
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = 0;
    }

    // Place elements in the appropriate bucket
    for (i = 0; i < n; i++) {
        bucket[arr[i]]++;
    }

    // Modify the array to store the sorted elements
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < bucket[i]; j++) {
            arr[j * MAX_SIZE + i] = i;
        }
    }
}

int main() {
    int arr[] = { 5, 2, 7, 1, 8, 4, 6, 3 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Perform bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}