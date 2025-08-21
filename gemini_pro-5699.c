//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: high level of detail
// An example of sorting an array of integers in ascending order using the quicksort algorithm.

#include <stdio.h>
#include <stdlib.h>

// Function to swap two elements in an array.
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition the array into two subarrays, one containing the elements less than or equal to the pivot, and the other containing the elements greater than the pivot.
int partition(int *array, int low, int high) {
    int pivot = array[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (array[j] <= pivot) {
            i++;
            swap(&array[i], &array[j]);
        }
    }

    swap(&array[i + 1], &array[high]);

    return i + 1;
}

// Function to sort the array using the quicksort algorithm.
void quicksort(int *array, int low, int high) {
    if (low < high) {
        int partitionIndex = partition(array, low, high);

        quicksort(array, low, partitionIndex - 1);
        quicksort(array, partitionIndex + 1, high);
    }
}

// Function to print the array.
void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Main function.
int main() {
    int array[] = {10, 7, 8, 9, 1, 5};
    int size = sizeof(array) / sizeof(array[0]);

    printf("Unsorted array: ");
    printArray(array, size);

    quicksort(array, 0, size - 1);

    printf("Sorted array: ");
    printArray(array, size);

    return 0;
}