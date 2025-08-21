//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 20

// Function to print the array
void printArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bubble sort
void bubbleSort(int arr[], int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                // Swap
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to perform selection sort
void selectionSort(int arr[], int size) {
    for(int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for(int j = i + 1; j < size; j++) {
            if(arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        // Swap
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

// Function to generate random numbers in the array
void generateRandomArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random number between 0 and 99
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generator
    
    int arr[ARRAY_SIZE];
    generateRandomArray(arr, ARRAY_SIZE); // Fill array with random numbers
    
    printf("Original Array:\n");
    printArray(arr, ARRAY_SIZE);
    
    // Applying Bubble Sort
    int bubbleSortedArray[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        bubbleSortedArray[i] = arr[i];
    }
    bubbleSort(bubbleSortedArray, ARRAY_SIZE);
    
    printf("Sorted Array (Bubble Sort):\n");
    printArray(bubbleSortedArray, ARRAY_SIZE);
    
    // Applying Selection Sort
    int selectionSortedArray[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        selectionSortedArray[i] = arr[i];
    }
    selectionSort(selectionSortedArray, ARRAY_SIZE);
    
    printf("Sorted Array (Selection Sort):\n");
    printArray(selectionSortedArray, ARRAY_SIZE);

    return 0;
}