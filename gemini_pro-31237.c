//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

// Function to sort an array using bucket sort
void bucketSort(int *arr, int n) {
    int i, j;
    int count[SIZE] = {0};

    // Count the occurrences of each element
    for (i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    // Add the occurrences of each element to the array
    for (i = 1; i < SIZE; i++) {
        count[i] += count[i - 1];
    }

    // Sort the array
    int sorted[n];
    for (i = n - 1; i >= 0; i--) {
        sorted[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }

    // Copy the sorted array back to the original array
    for (i = 0; i < n; i++) {
        arr[i] = sorted[i];
    }
}

// Function to print an array
void printArray(int *arr, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Driver code
int main() {
    int arr[] = {5, 3, 1, 7, 4, 1, 2, 8, 6, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}