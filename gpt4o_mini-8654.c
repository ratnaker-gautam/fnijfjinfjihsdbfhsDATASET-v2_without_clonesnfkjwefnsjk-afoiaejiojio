//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void printArray(int arr[], int size);
void swap(int* a, int* b);
void bubbleSort(int arr[], int size);

// Main function
int main() {
    srand(time(0)); // Seed the random number generator
    int size = 10;   // Size of the array
    int arr[size];   // Declare an array

    // Populate the array with random numbers
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }

    printf("🎉 Unsorted Array: 🎉\n");
    printArray(arr, size); // Print unsorted array

    bubbleSort(arr, size); // Call the bubble sort function

    printf("🎊 Sorted Array: 🎊\n");
    printArray(arr, size); // Print sorted array

    return 0;
}

// Function to print the elements of an array
void printArray(int arr[], int size) {
    printf("[ ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]); // Print each element
    }
    printf("]\n");
}

// Function to swap two elements
void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// Bubble Sort implementation
void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        // Track whether a swap was made
        int swapped = 0;
        // Perform a pass through the array
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]); // Swap elements
                swapped = 1; // Mark that a swap took place
            }
        }
        // If no two elements were swapped, the array is sorted
        if (!swapped) {
            break; // Early termination
        }
        printf("Pass %d: ", i + 1); // Indicate which pass we're on
        printArray(arr, size); // Print array after this pass
    }
}