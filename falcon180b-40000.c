//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to print the current state of the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bubble sort on the array
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    // Initialize the array with random numbers between 1 and 100
    int arr[SIZE] = {0};
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100 + 1;
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    printArray(arr, SIZE);

    // Perform bubble sort on the array
    bubbleSort(arr, SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    printArray(arr, SIZE);

    return 0;
}