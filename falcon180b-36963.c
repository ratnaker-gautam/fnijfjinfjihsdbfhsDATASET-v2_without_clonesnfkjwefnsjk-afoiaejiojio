//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000 // Maximum size of the array

// Function to perform linear search
int linear_search(int arr[], int size, int target) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1; // Target not found
}

// Function to perform binary search
int binary_search(int arr[], int size, int target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1; // Target not found
}

int main() {
    int arr[MAX_SIZE], size, target, choice;

    // Initialize the array with random integers
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Get the size of the array from the user
    printf("Enter the size of the array (maximum %d): ", MAX_SIZE);
    scanf("%d", &size);

    // Get the target value to search for
    printf("Enter the target value to search for: ");
    scanf("%d", &target);

    // Get the search algorithm choice from the user
    printf("Choose a search algorithm:\n1. Linear search\n2. Binary search\n");
    scanf("%d", &choice);

    // Perform the chosen search algorithm
    int result = -1;
    switch (choice) {
        case 1:
            result = linear_search(arr, size, target);
            break;
        case 2:
            result = binary_search(arr, size, target);
            break;
        default:
            printf("Invalid choice. Exiting...\n");
            exit(1);
    }

    // Print the result of the search
    if (result == -1) {
        printf("Target not found in the array.\n");
    } else {
        printf("Target found at index %d.\n", result);
    }

    return 0;
}