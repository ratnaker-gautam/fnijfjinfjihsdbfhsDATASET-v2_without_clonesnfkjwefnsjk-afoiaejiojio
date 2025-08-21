//Gemma-7B DATASET v1.0 Category: Sorting ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

int main() {

    int n = 10; // Number of elements to be sorted
    int arr[n]; // Array to store the elements

    // Populate the array with some random numbers
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array in ascending order using the quicksort algorithm
    quickSort(arr, 0, n - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int partitionIndex = partition(arr, low, high);

        quickSort(arr, low, partitionIndex - 1);
        quickSort(arr, partitionIndex + 1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivotElement = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivotElement) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int partitionIndex = i + 1;
    return partitionIndex;
}