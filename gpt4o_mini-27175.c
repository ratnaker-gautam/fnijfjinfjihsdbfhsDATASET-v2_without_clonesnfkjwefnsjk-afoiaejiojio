//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h> // For random number generation
#include <stdbool.h>

#define MAX_ELEMENTS 100

// Function prototypes
void generateArray(int *arr, int size);
void displayArray(int *arr, int size);
bool linearSearch(int *arr, int size, int target);
bool binarySearch(int *arr, int size, int target);
void sortArray(int *arr, int size);

// Main function
int main() {
    int arr[MAX_ELEMENTS];
    int choice, target, size = 20;

    // Generate an array of random numbers
    generateArray(arr, size);
    printf("Generated Array: ");
    displayArray(arr, size);

    while (1) {
        printf("\nSearch Menu:\n");
        printf("1. Linear Search\n");
        printf("2. Binary Search (Requires Sorted Array)\n");
        printf("3. Exit\n");
        printf("Choose a searching method (1-3): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Linear Search
                printf("Enter the number to search (Linear Search): ");
                scanf("%d", &target);
                if (linearSearch(arr, size, target)) {
                    printf("Number %d found using Linear Search!\n", target);
                } else {
                    printf("Number %d not found using Linear Search.\n", target);
                }
                break;

            case 2: // Binary Search
                sortArray(arr, size);
                printf("Sorted Array for Binary Search: ");
                displayArray(arr, size);
                printf("Enter the number to search (Binary Search): ");
                scanf("%d", &target);
                if (binarySearch(arr, size, target)) {
                    printf("Number %d found using Binary Search!\n", target);
                } else {
                    printf("Number %d not found using Binary Search.\n", target);
                }
                break;

            case 3: // Exit
                printf("Exiting the program.\n");
                exit(0);

            default:
                printf("Invalid choice. Please choose again.\n");
                break;
        }
    }
}

// Function to generate an array of random integers
void generateArray(int *arr, int size) {
    srand(time(0)); // Seed for random generation
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

// Function to display the array
void displayArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function for linear search
bool linearSearch(int *arr, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return true; // Target found
        }
    }
    return false; // Target not found
}

// Function to sort the array using Bubble Sort
void sortArray(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function for binary search
bool binarySearch(int *arr, int size, int target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;

        // Check if target is present at mid
        if (arr[mid] == target) {
            return true;
        }

        // If target is greater, ignore left half
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            // If target is smaller, ignore right half
            right = mid - 1;
        }
    }
    return false; // Target not found
}