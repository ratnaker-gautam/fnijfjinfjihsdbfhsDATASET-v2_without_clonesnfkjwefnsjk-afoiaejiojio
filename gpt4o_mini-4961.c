//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // The number of elements to sort
#define RANGE 100 // Range of numbers to generate

// Function prototypes
void generateRandomArray(int arr[], int size);
void printArray(const int arr[], int size);
void bubbleSort(int arr[], int size);
void swap(int *a, int *b);

int main() {
    int arr[SIZE];
    
    // Seed the random number generator
    srand((unsigned int)time(NULL));
    
    // Generate array with random values
    generateRandomArray(arr, SIZE);
    
    printf("Original Array:\n");
    printArray(arr, SIZE);
    
    // Start sorting
    printf("\nSorting the array...\n");
    bubbleSort(arr, SIZE);
    
    printf("Sorted Array:\n");
    printArray(arr, SIZE);
    
    return 0;
}

// Function to fill an array with random numbers
void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % RANGE; // Random number between 0 and RANGE-1
    }
}

// Function to print the elements of the array
void printArray(const int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to sort the array using Bubble Sort
void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Function to swap two integers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}