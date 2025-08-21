//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: mathematical
#include <stdio.h>
#include <stdbool.h>

// Function declaration for the bubble sort algorithm
void bubbleSort(int arr[], int n);
void printArray(const int arr[], int size);

// Main function to execute the program
int main() {
    // Define an array of integers; these represent elements to be sorted
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]); // Calculate number of elements in the array

    // Output the unsorted array
    printf("Unsorted array:\n");
    printArray(arr, n);

    // Perform bubble sort and calculate number of iterations
    bubbleSort(arr, n);

    // Output the sorted array
    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}

// Function that implements the Bubble Sort algorithm
void bubbleSort(int arr[], int n) {
    int i, j, temp;
    bool swapped;

    // Applying the Bubble Sort logic
    for (i = 0; i < n - 1; i++) {
        // Initialize swapped as false before starting inner loop
        swapped = false;

        // Iterate through the array from 0 to n-i-1
        for (j = 0; j < n - i - 1; j++) {
            // If the element found is greater than the next element
            if (arr[j] > arr[j + 1]) {
                // Swap the elements
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                // Set swapped to true indicating a swap occurred
                swapped = true;
            }
            // Print iteration information
            printf("Iteration (%d, %d): ", i, j);
            printArray(arr, n);
        }

        // If no two elements were swapped, then the array is already sorted
        if (!swapped) {
            break;
        }
    }
}

// Function to print the contents of an array
void printArray(const int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}