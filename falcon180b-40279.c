//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

int main() {
    int arr[SIZE];
    int i, n, max;

    // Fill the array with random numbers
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Find the maximum value in the array
    max = arr[0];
    for (i = 1; i < SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    // Create buckets
    int *buckets[max + 1];
    for (i = 0; i <= max; i++) {
        buckets[i] = calloc(SIZE, sizeof(int));
    }

    // Place elements into buckets
    for (i = 0; i < SIZE; i++) {
        int bucket_index = arr[i] / 10; // Divide by 10 to get the index of the bucket
        int *bucket = buckets[bucket_index];
        int j;
        for (j = 0; j < bucket_index; j++) {
            bucket = realloc(bucket, sizeof(int) * (j + 1));
        }
        bucket[j] = arr[i];
    }

    // Sort each bucket
    for (i = 0; i <= max; i++) {
        int *bucket = buckets[i];
        int n = 0;
        for (int j = 0; j < SIZE; j++) {
            if (bucket[j]!= 0) {
                arr[n++] = bucket[j];
            }
        }
    }

    // Print the sorted array
    printf("Sorted array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}