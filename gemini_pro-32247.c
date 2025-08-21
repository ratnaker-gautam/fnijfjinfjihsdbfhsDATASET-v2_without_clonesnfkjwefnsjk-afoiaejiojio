//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: automated
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of elements in the array
#define MAX_SIZE 100

// Function to sort an array of integers in ascending order using the bubble sort algorithm
void bubbleSort(int *arr, int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to print an array of integers
void printArray(int *arr, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to generate a random array of integers
void generateRandomArray(int *arr, int n) {
    int i;
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }
}

// Main function
int main() {
    // Declare an array of integers
    int arr[MAX_SIZE];

    // Generate a random array of integers
    generateRandomArray(arr, MAX_SIZE);

    // Print the original array
    printf("Original array:\n");
    printArray(arr, MAX_SIZE);

    // Sort the array using the bubble sort algorithm
    bubbleSort(arr, MAX_SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    printArray(arr, MAX_SIZE);

    return 0;
}