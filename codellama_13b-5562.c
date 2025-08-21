//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: scalable
/*
 * Sorting Example Program
 *
 * This program sorts an array of integers using a scalable sorting algorithm
 *
 * Author: [Your Name]
 */

#include <stdio.h>

#define ARRAY_SIZE 10

// Function prototypes
void printArray(int arr[], int size);
void bubbleSort(int arr[], int size);
void selectionSort(int arr[], int size);

int main() {
    int arr[ARRAY_SIZE] = {5, 2, 9, 1, 3, 7, 10, 4, 8, 6};

    printf("Original Array:\n");
    printArray(arr, ARRAY_SIZE);

    // Sort the array using bubble sort
    bubbleSort(arr, ARRAY_SIZE);

    printf("\nSorted Array:\n");
    printArray(arr, ARRAY_SIZE);

    return 0;
}

// Function to print an array
void printArray(int arr[], int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Bubble sort algorithm
void bubbleSort(int arr[], int size) {
    int i, j, temp;

    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Selection sort algorithm
void selectionSort(int arr[], int size) {
    int i, j, min_idx, temp;

    for (i = 0; i < size - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }

        if (min_idx != i) {
            temp = arr[min_idx];
            arr[min_idx] = arr[i];
            arr[i] = temp;
        }
    }
}