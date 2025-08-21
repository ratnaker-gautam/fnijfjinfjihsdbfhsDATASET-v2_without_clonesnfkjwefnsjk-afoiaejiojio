//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdbool.h>

// The Grand Sorting Adventure
// One day, in a land of Numbers, a brave algorithm named Bubble Sort was tasked 
// with organizing the Kingdom of Integers. Join Bubble on this journey of order!

// Function to perform the Bubble Sort
void bubbleSort(int arr[], int n) {
    bool swapped; // A flag to track if a swap occurred
    // The Grand Loop of Adventure
    for (int i = 0; i < n - 1; i++) {
        swapped = false; // Reset the flag at the start of each pass
        // The Quest of Comparisons
        for (int j = 0; j < n - i - 1; j++) {
            // The Battle of Values
            if (arr[j] > arr[j + 1]) {
                // The Great Swap!
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true; // Mark that a swap has occurred
            }
        }
        // If no elements were swapped, the array is sorted
        if (!swapped) {
            break; // No more adventures required!
        }
    }
}

// Function to print the array
void printArray(int arr[], int size) {
    printf("The Sorted Kingdom of Integers: \n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function - The Starting Point of the Adventure
int main() {
    printf("Welcome to the Grand Sorting Adventure!\n");

    // The starting array – a brave group of integers on a quest to sort themselves
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("The Unsung Heroes (Unsorted Array): \n");
    printArray(arr, n); // Displaying our unsorted heroes

    // The Moment of Truth - Sorting the group
    bubbleSort(arr, n);

    // Celebrating their victory - the sorted array
    printArray(arr, n);

    return 0; // End of the Adventure
}