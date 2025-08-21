//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000

typedef struct {
    int key;
    int index;
} Element;

void bucketSort(Element arr[], int n) {
    int i, j, k, max, min;
    Element temp;
    max = arr[0].key;
    min = arr[0].key;

    // Find the maximum and minimum values in the array
    for (i = 1; i < n; i++) {
        if (arr[i].key > max) {
            max = arr[i].key;
        } else if (arr[i].key < min) {
            min = arr[i].key;
        }
    }

    // Calculate the range and bucket size
    int range = max - min + 1;
    int bucket_size = range / n;

    // Create an empty array of buckets
    Element bucket[n];

    // Place each element in the correct bucket
    for (i = 0; i < n; i++) {
        k = (arr[i].key - min) / bucket_size;
        if (k >= n) {
            k = n - 1;
        }
        bucket[k].key = arr[i].key;
        bucket[k].index = i;
    }

    // Sort each bucket using insertion sort
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (bucket[i].key > bucket[j].key) {
                temp = bucket[i];
                bucket[i] = bucket[j];
                bucket[j] = temp;
            }
        }
    }

    // Copy the sorted elements back into the original array
    for (i = 0; i < n; i++) {
        arr[i].key = bucket[i].key;
        arr[i].index = bucket[i].index;
    }
}

int main() {
    int i, n;
    Element arr[MAX_SIZE];
    srand(time(NULL));

    // Generate random integers between 1 and 100
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i].key = rand() % 100 + 1;
        arr[i].index = i;
    }

    // Sort the array using bucket sort
    bucketSort(arr, MAX_SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i].key);
    }
    printf("\n");

    return 0;
}