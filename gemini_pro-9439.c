//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>

// Define the bucket size
#define BUCKET_SIZE 10

// Create a bucket sort function
void bucketSort(int *array, int size) {
    // Create an array of buckets
    int **buckets = (int **)malloc(sizeof(int *) * BUCKET_SIZE);

    // Initialize the buckets
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (int *)malloc(sizeof(int) * size);
    }

    // Distribute the elements into the buckets
    for (int i = 0; i < size; i++) {
        int bucketIndex = array[i] / BUCKET_SIZE;
        buckets[bucketIndex][i] = array[i];
    }

    // Sort the elements in each bucket
    for (int i = 0; i < BUCKET_SIZE; i++) {
        selectionSort(buckets[i], size);
    }

    // Merge the buckets back into the array
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        for (int j = 0; j < size; j++) {
            array[index++] = buckets[i][j];
        }
    }

    // Free the memory allocated for the buckets
    for (int i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i]);
    }
    free(buckets);
}

// Create a selection sort function
void selectionSort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[minIndex]) {
                minIndex = j;
            }
        }
        int temp = array[minIndex];
        array[minIndex] = array[i];
        array[i] = temp;
    }
}

// Create a main function to test the bucket sort function
int main() {
    // Create an unsorted array
    int array[] = {4, 2, 7, 1, 3, 6, 9, 5, 8};
    int size = sizeof(array) / sizeof(array[0]);

    // Print the unsorted array
    printf("Unsorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    // Sort the array using bucket sort
    bucketSort(array, size);

    // Print the sorted array
    printf("\nSorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}