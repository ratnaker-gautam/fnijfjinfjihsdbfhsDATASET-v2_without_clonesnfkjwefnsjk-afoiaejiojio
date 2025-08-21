//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

// Function to perform binary search on a sorted array
int binarySearch(int arr[], int size, int target) {
    int left = 0, right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        // Check if target is present at mid
        if (arr[mid] == target) {
            return mid;  // Target found, return index
        }

        // If target is greater, ignore left half
        if (arr[mid] < target) {
            left = mid + 1;
        } else {  // If target is smaller, ignore right half
            right = mid - 1;
        }
    }

    return -1;  // Target not found
}

// Function to display search results
void displayResult(int index, int target) {
    if (index != -1) {
        printf("Target %d found at index %d.\n", target, index);
    } else {
        printf("Target %d not found in the array.\n", target);
    }
}

// Function to generate a sorted array for testing purposes
int* generateSortedArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < size; i++) {
        array[i] = i * 2;  // Create an array of even numbers
    }

    return array;
}

// Main function to drive the program
int main() {
    printf("Welcome to the Visionary Binary Search Program!\n");

    // Define the size of the array
    int size = 100;
    int* sortedArray = generateSortedArray(size);

    // Prompt user for the target value to search
    int target;
    printf("Please enter the target number to search (even numbers between 0 and %d): ", (size - 1) * 2);
    scanf("%d", &target);

    // Perform binary search
    int resultIndex = binarySearch(sortedArray, size, target);

    // Display the results
    displayResult(resultIndex, target);

    // Free the allocated memory for the sorted array
    free(sortedArray);
    printf("Thank you for using the Visionary Binary Search Program!\n");

    return 0;
}