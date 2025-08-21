//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to compare two integers
int compare(const void *a, const void *b) {
    if (*(int *)a > *(int *)b)
        return 1;
    else if (*(int *)a < *(int *)b)
        return -1;
    else
        return 0;
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    int i, j, max = arr[0], min = arr[0], range;
    int *bucket[MAX_SIZE];

    // Find the maximum and minimum values in the array
    for (i = 1; i < n; i++) {
        if (arr[i] > max)
            max = arr[i];
        if (arr[i] < min)
            min = arr[i];
    }

    // Calculate the range of the array
    range = max - min + 1;

    // Create an empty bucket for each possible value
    for (i = 0; i < range; i++) {
        bucket[i] = (int *)malloc(n * sizeof(int));
    }

    // Place each element in its corresponding bucket
    for (i = 0; i < n; i++) {
        j = (arr[i] - min) * n / (max - min);
        bucket[j] = realloc(bucket[j], (j + 1) * sizeof(int));
        bucket[j][j] = arr[i];
    }

    // Sort each bucket using insertion sort
    for (i = 0; i < range; i++) {
        qsort(bucket[i], n, sizeof(int), compare);
    }

    // Merge the sorted buckets back into the original array
    for (i = 0; i < range; i++) {
        for (j = 0; j < n; j++) {
            arr[i * n + j] = bucket[i][j];
        }
    }

    // Free the memory allocated for the buckets
    for (i = 0; i < range; i++) {
        free(bucket[i]);
    }
}

// Main function
int main() {
    int arr[] = { 5, 2, 9, 1, 5, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Perform bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}