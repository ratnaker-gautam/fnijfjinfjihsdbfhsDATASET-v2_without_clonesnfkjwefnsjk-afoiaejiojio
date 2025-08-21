//Falcon-180B DATASET v1.0 Category: Sorting ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to generate random integers between min and max
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform selection sort
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(&arr[i], &arr[minIndex]);
    }
}

int main() {
    srand(time(NULL));

    // Initialize the array with random integers
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = randInt(1, 100);
    }

    // Print the unsorted array
    printf("Unsorted Array:\n");
    printArray(arr, SIZE);

    // Perform selection sort
    selectionSort(arr, SIZE);

    // Print the sorted array
    printf("Sorted Array:\n");
    printArray(arr, SIZE);

    return 0;
}