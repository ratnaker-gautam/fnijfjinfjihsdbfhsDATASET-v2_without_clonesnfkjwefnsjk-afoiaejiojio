//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MIN_VALUE 1
#define MAX_VALUE 100

int main() {
    int arr[MAX_SIZE];
    int size;

    // Generate a random array of integers
    srand(time(NULL));
    size = rand() % MAX_SIZE + 1;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_VALUE + MIN_VALUE;
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using quicksort
    quicksort(arr, 0, size - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Quicksort implementation
void quicksort(int arr[], int low, int high) {
    int pivotIndex = rand() % (high - low + 1) + low;
    int pivotValue = arr[pivotIndex];
    swap(arr[pivotIndex], arr[high]);

    // Partition the array around the pivot value
    int partitionIndex = partition(arr, low, high);

    // Recursively sort the left and right partitions
    quicksort(arr, low, partitionIndex - 1);
    quicksort(arr, partitionIndex + 1, high);
}

// Partition function for quicksort
int partition(int arr[], int low, int high) {
    int pivotValue = arr[high];
    int pivotIndex = low;

    for (int i = low; i < high; i++) {
        if (arr[i] <= pivotValue) {
            swap(arr[i], arr[pivotIndex]);
            pivotIndex++;
        }
    }

    swap(arr[pivotIndex], arr[high]);
    return pivotIndex;
}

// Swap function for quicksort
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}