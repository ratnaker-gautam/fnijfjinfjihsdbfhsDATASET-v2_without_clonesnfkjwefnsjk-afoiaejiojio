//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>

// Function to perform bucket sort
void bucketSort(int arr[], int size) {
    int *bucket[100]; // Assuming maximum 100 buckets
    int min_val, max_val;

    if (size <= 0) {
        return;
    }

    // Find the minimum and maximum values in the array
    min_val = arr[0];
    max_val = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    // Allocate memory for buckets
    for (int i = 0; i < 100; i++) {
        bucket[i] = NULL;
    }

    // Initialize bucket array
    for (int i = 0; i < size; i++) {
        int bucket_num = (arr[i] - min_val) / (max_val - min_val); // Calculate bucket number
        if (bucket_num >= 100) {
            bucket_num = 100;
        }
        if (bucket[bucket_num] == NULL) {
            bucket[bucket_num] = malloc(sizeof(int)); // Allocate memory for bucket
        }
        bucket[bucket_num][bucket_num] = arr[i]; // Add element to the appropriate bucket
    }

    // Merge sorted buckets
    for (int i = 0; i < 100; i++) {
        if (bucket[i]!= NULL) {
            for (int j = 0; j < bucket[i][0]; j++) {
                arr[i] = bucket[i][j];
                i++;
            }
        }
    }
}

int main() {
    int arr[] = {5, 2, 8, 1, 9, 3};
    int size = sizeof(arr) / sizeof(arr[0]);
    bucketSort(arr, size);
    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}