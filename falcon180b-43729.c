//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to find the minimum value in an array
int findMin(int arr[], int n) {
    int min = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    int buckets[MAX];
    int i, j;

    // Initialize all buckets to zero
    for (i = 0; i < MAX; i++) {
        buckets[i] = 0;
    }

    // Place elements in appropriate buckets
    for (i = 0; i < n; i++) {
        int bucketIndex = arr[i] / 10;
        buckets[bucketIndex]++;
    }

    // Sort each bucket
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < buckets[i]; j++) {
            int index = (i * 10) + j;
            arr[index] = i * 10;
            buckets[i]--;
        }
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function
int main() {
    int arr[] = { 37, 12, 22, 5, 33, 2, 15, 47, 10 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Call bucketSort function
    bucketSort(arr, n);

    // Print sorted array
    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}