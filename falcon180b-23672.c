//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to find the maximum element in an array
int max(int arr[], int n) {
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
    int max_val = max(arr, n);
    int range = max_val / n;
    int* buckets[MAX_SIZE];

    // Create empty buckets
    for (int i = 0; i < n; i++) {
        buckets[i] = (int*) malloc(sizeof(int) * range);
    }

    // Distribute elements into buckets
    for (int i = 0; i < n; i++) {
        int bucket_index = arr[i] / range;
        int* bucket = buckets[bucket_index];
        int j = 0;
        while (j < range && bucket[j]!= 0) {
            j++;
        }
        bucket[j] = arr[i];
    }

    // Sort each bucket using insertion sort
    for (int i = 0; i < n; i++) {
        insertionSort(buckets[i], range);
    }

    // Merge sorted buckets into final array
    int k = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < range; j++) {
            arr[k++] = buckets[i][j];
        }
    }
    free(buckets);
}

// Function to perform insertion sort
void insertionSort(int arr[], int n) {
    int i;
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

// Main function
int main() {
    int arr[] = { 3, 1, 4, 2, 8, 5, 7, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}