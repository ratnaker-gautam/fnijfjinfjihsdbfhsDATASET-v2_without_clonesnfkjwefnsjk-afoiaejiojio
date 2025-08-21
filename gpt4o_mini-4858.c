//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Function to perform a linear search on an array of integers */
int linear_search(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i; // Target found; return its index
        }
    }
    return -1; // Target not found
}

/* Function to perform a binary search on a sorted array of integers */
int binary_search(int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2; // Calculate mid index
        if (arr[mid] == target) {
            return mid; // Target found; return its index
        }
        if (arr[mid] < target) {
            left = mid + 1; // Target is in the right half
        } else {
            right = mid - 1; // Target is in the left half
        }
    }
    return -1; // Target not found
}

/* Function to populate an array with random integers */
void populate_array(int arr[], int size, int lower_bound, int upper_bound) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % (upper_bound - lower_bound + 1) + lower_bound; // Random integer
    }
}

/* Function to sort an array using bubble sort */
void bubble_sort(int arr[], int size) {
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

/* Main function performing searches and demonstrating the algorithms */
int main() {
    int size = 20; // Define size of the array
    int lower_bound = 1, upper_bound = 100; // Define bounds for random numbers
    int arr[size]; // Declare array
    memset(arr, 0, sizeof(arr)); // Initialize array to zero

    // Populate the array with random integers
    populate_array(arr, size, lower_bound, upper_bound);

    // Display the unsorted array
    printf("Unsorted Array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array
    bubble_sort(arr, size);

    // Display the sorted array
    printf("Sorted Array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Define a target to search for in the array
    int target = arr[rand() % size]; // Select a random target from the sorted array
    printf("Searching for target: %d\n", target);

    // Perform linear search
    int linear_result = linear_search(arr, size, target);
    if (linear_result != -1) {
        printf("Linear Search: Target found at index %d\n", linear_result);
    } else {
        printf("Linear Search: Target not found\n");
    }

    // Perform binary search
    int binary_result = binary_search(arr, size, target);
    if (binary_result != -1) {
        printf("Binary Search: Target found at index %d\n", binary_result);
    } else {
        printf("Binary Search: Target not found\n");
    }

    // Exit the program
    return 0;
}