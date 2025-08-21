//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    int i, j, k, min_index, max_index, temp;
    int bucket[100]; // Number of buckets is 100
    
    // Create buckets
    for (i = 0; i < 100; i++) {
        bucket[i] = 0;
    }
    
    // Sort elements into buckets
    for (i = 0; i < n; i++) {
        k = arr[i] / 10; // Each bucket contains 10 elements
        bucket[k]++; // Increment the count in the appropriate bucket
    }
    
    // Merge elements back into original array
    for (i = 0; i < 100; i++) {
        min_index = 0;
        max_index = bucket[i];
        for (j = 0; j < max_index; j++) {
            k = arr[j] / 10; // Each bucket contains 10 elements
            if (k == i) {
                min_index = j;
                break;
            }
        }
        temp = arr[min_index]; // Exchange elements
        for (j = min_index + 1; j < max_index; j++) {
            arr[j] = arr[j + 1];
        }
        arr[max_index] = temp;
    }
}

int main() {
    int arr[] = {7, 2, 9, 5, 1, 8, 6, 4, 3};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Unsorted array: ");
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