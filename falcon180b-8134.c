//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 1000

// Function to find the maximum element in an array
int findMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to perform the bucket sort
void bucketSort(int arr[], int n) {
    int buckets[MAX_SIZE];
    int max = findMax(arr, n);

    // Initialize the bucket counts to zero
    for (int i = 0; i < MAX_SIZE; i++) {
        buckets[i] = 0;
    }

    // Count the number of elements in each bucket
    for (int i = 0; i < n; i++) {
        int bucket = (int) (arr[i] * MAX_SIZE / max);
        buckets[bucket]++;
    }

    // Place the elements in the correct buckets
    for (int i = 0; i < n; i++) {
        int bucket = (int) (arr[i] * MAX_SIZE / max);
        buckets[bucket]--;
        arr[--buckets[bucket]] = arr[i];
    }
}

int main() {
    int arr[] = { 37, 45, 85, 12, 67, 22, 75, 33, 91, 56 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Perform the bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}