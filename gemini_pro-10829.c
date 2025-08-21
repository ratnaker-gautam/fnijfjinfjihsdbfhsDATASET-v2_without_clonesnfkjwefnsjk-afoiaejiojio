//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10
#define BUCKET_SIZE 10

// The bucket sort algorithm
void bucket_sort(int *arr, int size) {
    // Create buckets
    int buckets[BUCKET_COUNT][BUCKET_SIZE];
    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < BUCKET_SIZE; j++) {
            buckets[i][j] = 0;
        }
    }

    // Distribute elements into buckets
    for (int i = 0; i < size; i++) {
        int bucket_index = arr[i] / BUCKET_SIZE;
        int bucket_pos = arr[i] % BUCKET_SIZE;
        buckets[bucket_index][bucket_pos]++;
    }

    // Merge buckets into the original array
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < BUCKET_SIZE; j++) {
            for (int k = 0; k < buckets[i][j]; k++) {
                arr[index++] = i * BUCKET_SIZE + j;
            }
        }
    }
}

// Print the array
void print_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    // The array to be sorted
    int arr[] = {5, 3, 1, 7, 4, 12, 6, 10, 9, 8};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Sort the array
    bucket_sort(arr, size);

    // Print the sorted array
    print_array(arr, size);

    return 0;
}