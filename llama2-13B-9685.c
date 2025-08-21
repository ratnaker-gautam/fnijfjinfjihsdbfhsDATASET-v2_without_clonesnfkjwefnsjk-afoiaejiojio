//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10
#define SORT_ALGO_COUNT 5

// Declare an array of integers and a pointer to the array
int arr[ARRAY_SIZE] = {42, 21, 99, 13, 67, 23, 41, 11, 76, 32};
int *pArr = arr;

// Declare a function to print the array elements
void printArr(int *arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}

// Declare a function to swap two elements in the array
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Declare a function to sort the array using bubble sort
void bubbleSort(int *arr, int size) {
    int i, j;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (*(arr + j) > *(arr + j + 1)) {
                swap(arr + j, arr + j + 1);
            }
        }
    }
}

// Declare a function to sort the array using quicksort
void quicksort(int *arr, int size) {
    int pivot, i, j;
    pivot = partition(arr, size, 0);
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (*(arr + j) < pivot) {
                swap(arr + j, arr + j + 1);
            }
        }
    }
}

// Declare a function to partition the array using quickselect
int partition(int *arr, int size, int pivot) {
    int i, j, temp;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (*(arr + j) < pivot) {
                temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
                j++;
            }
        }
    }
    return pivot;
}

// Declare a function to print the sorted array
void printSortedArr(int *arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    // Initialize the array with random integers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using bubble sort
    bubbleSort(arr, ARRAY_SIZE);

    // Print the sorted array
    printSortedArr(arr, ARRAY_SIZE);

    // Sort the array using quicksort
    quicksort(arr, ARRAY_SIZE);

    // Print the sorted array again
    printSortedArr(arr, ARRAY_SIZE);

    return 0;
}