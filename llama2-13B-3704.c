//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100
#define SORTING_ALGORITHM "C Sorting"

// Function to swap two elements in an array
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using quicksort
void quicksort(int arr[], int low, int high) {
    int i, j, pivot;
    pivot = arr[low];
    i = low + 1;
    j = high;
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }
    if (low < j) quicksort(arr, low, j);
    if (i < high) quicksort(arr, i, high);
}

// Function to sort the array using insertion sort
void insertionsort(int arr[], int low, int high) {
    int i, j, temp;
    for (i = low + 1; i <= high; i++) {
        temp = arr[i];
        for (j = low; j < i; j++) {
            if (arr[j] > temp) break;
            arr[j + 1] = arr[j];
        }
        arr[j + 1] = temp;
    }
}

int main() {
    int arr[MAX_ARRAY_SIZE] = {0};
    int i, n;
    clock_t start, end;

    // Generate a random array of integers
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Display the unsorted array
    printf("Unsorted array: \n");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using quicksort
    quicksort(arr, 0, MAX_ARRAY_SIZE - 1);

    // Display the sorted array
    printf("Sorted array: \n");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using insertion sort
    insertionsort(arr, 0, MAX_ARRAY_SIZE - 1);

    // Display the sorted array again
    printf("Sorted array (insertion sort): \n");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Measure the time taken for each sort
    start = clock();
    quicksort(arr, 0, MAX_ARRAY_SIZE - 1);
    end = clock();
    printf("Quicksort time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    start = clock();
    insertionsort(arr, 0, MAX_ARRAY_SIZE - 1);
    end = clock();
    printf("Insertion sort time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}