//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

// Function to get the maximum element in the array
int getMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    int bucket[MAX_SIZE] = {0};
    int max = getMax(arr, n);

    // Create buckets
    for (int i = 0; i <= max; i++) {
        bucket[i] = 0;
    }

    // Place elements in buckets
    for (int i = 0; i < n; i++) {
        bucket[arr[i]]++;
    }

    // Place elements back in array
    for (int i = 0; i < n; i++) {
        while (bucket[arr[i]] == 0) {
            printf("Error: Bucket overflow\n");
            exit(0);
        }
        arr[i] = i;
        bucket[arr[i]]--;
    }
}

// Function to print array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {5, 8, 3, 1, 6, 9, 2, 7, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Perform bucket sort
    bucketSort(arr, n);

    // Print sorted array
    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}