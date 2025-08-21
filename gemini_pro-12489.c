//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Custom comparator function
int compare(const void *a, const void *b) {
    return *(int *)a - *(int *)b;
}

// Introspective sorting algorithm
void introspectiveSort(int *array, int size) {
    // Base case: array is empty or has only one element
    if (size < 2) {
        return;
    }

    // Introspection step: find the median of the array
    int median = array[size / 2];

    // Partition the array into three parts: left, middle, and right
    int leftSize = 0;
    int rightSize = 0;
    for (int i = 0; i < size; i++) {
        if (array[i] < median) {
            leftSize++;
        } else if (array[i] > median) {
            rightSize++;
        }
    }
    int *leftArray = malloc(leftSize * sizeof(int));
    int *rightArray = malloc(rightSize * sizeof(int));
    int leftIndex = 0;
    int rightIndex = 0;
    for (int i = 0; i < size; i++) {
        if (array[i] < median) {
            leftArray[leftIndex++] = array[i];
        } else if (array[i] > median) {
            rightArray[rightIndex++] = array[i];
        }
    }

    // Recursively sort the left and right partitions
    introspectiveSort(leftArray, leftSize);
    introspectiveSort(rightArray, rightSize);

    // Merge the left, middle, and right partitions back into the original array
    int index = 0;
    for (int i = 0; i < leftSize; i++) {
        array[index++] = leftArray[i];
    }
    array[index++] = median;
    for (int i = 0; i < rightSize; i++) {
        array[index++] = rightArray[i];
    }

    // Free the allocated memory
    free(leftArray);
    free(rightArray);
}

// Main function
int main() {
    // Create an array of random numbers
    int array[10];
    for (int i = 0; i < 10; i++) {
        array[i] = rand() % 100;
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Sort the array using introspective sort
    introspectiveSort(array, 10);

    // Print the sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}