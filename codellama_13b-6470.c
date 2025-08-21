//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: lively
/*
 * A unique C sorting example program in a lively style
 *
 * This program sorts an array of integers using a combination
 * of bubble sort and insertion sort.
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// function to bubble sort an array
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// function to insertion sort an array
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// main function
int main() {
    int arr[] = {5, 2, 8, 3, 1, 6, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    // sort the array using bubble sort
    bubbleSort(arr, n);

    // print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // sort the array using insertion sort
    insertionSort(arr, n);

    // print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}