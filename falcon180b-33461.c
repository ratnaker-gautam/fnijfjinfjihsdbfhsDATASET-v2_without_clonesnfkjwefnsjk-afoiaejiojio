//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Function to search for an element in the array
int search(int arr[], int size, int element) {
    int i;

    // Iterate through the array
    for (i = 0; i < size; i++) {
        // If the element is found, return its index
        if (arr[i] == element) {
            return i;
        }
    }

    // If the element is not found, return -1
    return -1;
}

// Function to sort the array in ascending order using bubble sort
void bubble_sort(int arr[], int size) {
    int i, j, temp;

    // Iterate through the array
    for (i = 0; i < size - 1; i++) {
        // Iterate through the array again
        for (j = 0; j < size - i - 1; j++) {
            // If the current element is greater than the next element, swap them
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to print the array
void print_array(int arr[], int size) {
    int i;

    // Iterate through the array
    for (i = 0; i < size; i++) {
        // Print each element
        printf("%d ", arr[i]);
    }

    // Print a newline character
    printf("\n");
}

// Main function
int main() {
    int arr[MAX_SIZE];
    int size, element, index;

    // Initialize the array with random numbers
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Get the size of the array from the user
    printf("Enter the size of the array: ");
    scanf("%d", &size);

    // Sort the array in ascending order
    bubble_sort(arr, size);

    // Print the sorted array
    printf("Sorted array: ");
    print_array(arr, size);

    // Get the element to search for from the user
    printf("Enter the element to search for: ");
    scanf("%d", &element);

    // Search for the element in the array
    index = search(arr, size, element);

    // Print the result of the search
    if (index == -1) {
        printf("Element not found\n");
    } else {
        printf("Element found at index %d\n", index);
    }

    // Exit the program
    return 0;
}