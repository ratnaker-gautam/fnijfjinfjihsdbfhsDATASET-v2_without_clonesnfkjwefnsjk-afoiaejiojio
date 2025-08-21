//Code Llama-13B DATASET v1.0 Category: Bucket Sort Implementation ; Style: recursive
// Bucket Sort in C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void bucketSort(int arr[], int n) {
    int i, j;
    int buckets[10] = {0};

    // Count the number of elements in each bucket
    for (i = 0; i < n; i++) {
        buckets[arr[i] / 10]++;
    }

    // Sort each bucket
    for (i = 0; i < 10; i++) {
        int bucket[buckets[i]];
        for (j = 0; j < buckets[i]; j++) {
            bucket[j] = arr[j] % 10;
        }
        bucketSort(bucket, buckets[i]);
        for (j = 0; j < buckets[i]; j++) {
            arr[i * 10 + j] = bucket[j];
        }
    }
}

int main() {
    int arr[MAX];
    int n;

    // Generate random numbers
    srand(time(NULL));
    for (int i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array
    bucketSort(arr, MAX);

    // Print the sorted array
    for (int i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}