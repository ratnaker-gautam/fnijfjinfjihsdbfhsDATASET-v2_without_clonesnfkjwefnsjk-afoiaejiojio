//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

int main() {
    int arr[SIZE];
    int i, n;
    int max, min;

    // Initialize the array with random values
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Calculate the range of the array
    max = arr[0];
    min = arr[0];
    for (i = 1; i < SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    // Calculate the size of each bucket
    int bucketSize = (max - min) / SIZE + 1;

    // Initialize the buckets
    int buckets[SIZE];
    for (i = 0; i < SIZE; i++) {
        buckets[i] = 0;
    }

    // Place the elements in the buckets
    for (i = 0; i < SIZE; i++) {
        n = (arr[i] - min) / bucketSize;
        buckets[n]++;
    }

    // Modify the array to store the sorted elements
    for (i = SIZE - 1; i >= 0; i--) {
        for (n = 0; n < buckets[i]; n++) {
            arr[n * bucketSize + min] = i * bucketSize + min;
        }
    }

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}