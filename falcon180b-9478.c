//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000 // Maximum size of the array
#define MAX_RANGE 100 // Maximum range of the array

void generateArray(int arr[], int size) {
    srand(time(NULL)); // Seed the random number generator with the current time
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_RANGE; // Generate a random number between 0 and MAX_RANGE - 1
    }
}

void bucketSort(int arr[], int size) {
    int max = arr[0]; // Initialize the maximum value to the first element of the array
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) { // If the current element is greater than the maximum value, update the maximum value
            max = arr[i];
        }
    }

    // Allocate memory for the buckets
    int *buckets = (int *) malloc(sizeof(int) * max + 1);
    if (buckets == NULL) {
        printf("Error: Failed to allocate memory for the buckets.\n");
        exit(1);
    }

    // Initialize the buckets to zero
    for (int i = 0; i <= max; i++) {
        buckets[i] = 0;
    }

    // Place the elements in the appropriate buckets
    for (int i = 0; i < size; i++) {
        buckets[arr[i]]++; // Increment the count of the element in the bucket
    }

    // Modify the position of the elements to their final sorted position
    int index = 0; // Index of the first element in the sorted array
    for (int i = 0; i <= max; i++) {
        for (int j = 0; j < buckets[i]; j++) {
            arr[index++] = i; // Place the element in the sorted array
        }
    }

    free(buckets); // Free the memory allocated for the buckets
}

int main() {
    int size = MAX_SIZE; // Size of the array
    int arr[MAX_SIZE]; // Array to hold the elements

    generateArray(arr, size); // Generate random elements for the array

    printf("Original array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, size); // Sort the array using bucket sort

    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}