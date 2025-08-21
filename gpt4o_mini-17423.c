//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 20

// Function to generate a random array of integers
void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

// Function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Bubble sort function with visualization
void bubbleSort(int arr[], int size) {
    int temp;
    int isSorted;

    printf("Starting bubble sort...\n");
    
    for (int i = 0; i < size - 1; i++) {
        isSorted = 1; // Assume the array is sorted
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap the elements
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp; 
                
                isSorted = 0; // Array was not sorted
            }
            // Print the current state of the array
            printf("Current array state after comparing index %d and %d: ", j, j + 1);
            printArray(arr, size);
        }
        // If no swaps were made, break the loop
        if (isSorted) {
            break;
        }
    }
    
    printf("Array sorted successfully!\n");
}

// Main function
int main() {
    int array[ARRAY_SIZE];
    
    // Seed the random number generator
    srand(time(NULL));

    // Generate random array
    generateRandomArray(array, ARRAY_SIZE);
    
    // Print the original array
    printf("Original array:\n");
    printArray(array, ARRAY_SIZE);
    
    // Perform bubble sort
    bubbleSort(array, ARRAY_SIZE);
    
    // Print the sorted array
    printf("Sorted array:\n");
    printArray(array, ARRAY_SIZE);
    
    return 0;
}