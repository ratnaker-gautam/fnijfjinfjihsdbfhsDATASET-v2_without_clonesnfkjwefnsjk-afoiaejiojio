//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

// Function to sort elements in the bucket
void bucketSort(int arr[], int n) {
    int min_val = arr[0];
    int max_val = arr[0];
    int bucket_size = 10;
    int bucket_count = 0;
    int bucket[bucket_size];
    int i, j, k;

    // Initialize the array of buckets
    for (i = 0; i < bucket_size; i++) {
        bucket[i] = -1;
    }

    // Fill the buckets with elements
    for (i = 0; i < n; i++) {
        if (arr[i] < min_val) {
            min_val = arr[i];
            bucket[bucket_count] = min_val;
            bucket_count++;
        } else if (arr[i] > max_val) {
            max_val = arr[i];
            bucket[bucket_count] = max_val;
            bucket_count++;
        } else {
            bucket[arr[i] - min_val] = arr[i];
        }
    }

    // Sort the buckets
    for (i = 1; i < bucket_count; i++) {
        for (j = 0; j < bucket_count - i; j++) {
            if (bucket[j] > bucket[j + 1]) {
                int temp = bucket[j];
                bucket[j] = bucket[j + 1];
                bucket[j + 1] = temp;
            }
        }
    }

    // Copy sorted elements back to the original array
    for (i = 0; i < n; i++) {
        arr[i] = bucket[arr[i] - min_val];
    }
}

int main() {
    int arr[] = {4, 2, 9, 1, 6, 8, 3, 5, 7, 0};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}