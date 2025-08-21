//Falcon-180B DATASET v1.0 Category: Educational ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Function to swap two elements in an array
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition the array around a pivot element
int partition(int arr[], int low, int high, int pivot) {
    while (low <= high) {
        while (arr[low] < pivot) {
            low++;
        }
        while (arr[high] > pivot) {
            high--;
        }
        if (low <= high) {
            swap(&arr[low], &arr[high]);
            low++;
            high--;
        }
    }
    return low;
}

// Function to implement quicksort algorithm
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[(low + high) / 2];
        int partitionIndex = partition(arr, low, high, pivot);
        quickSort(arr, low, partitionIndex - 1);
        quickSort(arr, partitionIndex + 1, high);
    }
}

// Function to print the sorted array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
}

// Main function to run the program
int main() {
    int arr[] = {10, 7, 8, 9, 1, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    printf("Unsorted array: ");
    printArray(arr, size);
    quickSort(arr, 0, size - 1);
    printf("\nSorted array: ");
    printArray(arr, size);
    return 0;
}