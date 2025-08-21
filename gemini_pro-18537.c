//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// A utility function to find the maximum element in an array
int max(int arr[], int n) {
    int i, max = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// A function to perform bucket sort on an array
void bucketSort(int arr[], int n) {
    int i, j, k;
    int maxVal = max(arr, n);
    int bucketSize = maxVal / n;

    // Create n empty buckets
    struct bucket {
        int count;
        int* elements;
    } *buckets = malloc(n * sizeof(struct bucket));

    // Initialize all buckets
    for (i = 0; i < n; i++) {
        buckets[i].count = 0;
        buckets[i].elements = malloc(n * sizeof(int));
    }

    // Distribute the elements into the buckets
    for (i = 0; i < n; i++) {
        j = arr[i] / bucketSize;
        buckets[j].elements[buckets[j].count++] = arr[i];
    }

    // Sort the elements in each bucket
    for (i = 0; i < n; i++) {
        insertionSort(buckets[i].elements, buckets[i].count);
    }

    // Concatenate the sorted elements back into the array
    k = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < buckets[i].count; j++) {
            arr[k++] = buckets[i].elements[j];
        }
    }

    // Free the memory allocated for the buckets
    for (i = 0; i < n; i++) {
        free(buckets[i].elements);
    }
    free(buckets);
}

// A function to perform insertion sort on an array
void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int arr[] = { 4, 6, 2, 7, 1, 9, 3, 5, 8 };
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");
    return 0;
}