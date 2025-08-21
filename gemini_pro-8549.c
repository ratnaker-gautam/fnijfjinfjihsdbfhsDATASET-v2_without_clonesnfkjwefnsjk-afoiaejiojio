//GEMINI-pro DATASET v1.0 Category: Educational ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of elements in the array.
#define MAX_SIZE 100

// Define the maximum value for each element in the array.
#define MAX_VALUE 100

// Declare the array.
int arr[MAX_SIZE];

// Function to generate a random array.
void generate_random_array() {
    // Seed the random number generator.
    srand(time(NULL));

    // Generate a random number for each element in the array.
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % MAX_VALUE;
    }
}

// Function to print the array.
void print_array() {
    // Print the array.
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    // Print a newline character.
    printf("\n");
}

// Function to sort the array using the bubble sort algorithm.
void bubble_sort() {
    // Iterate over the array.
    for (int i = 0; i < MAX_SIZE - 1; i++) {
        // Iterate over the unsorted part of the array.
        for (int j = 0; j < MAX_SIZE - i - 1; j++) {
            // If the current element is greater than the next element, swap them.
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to main().
int main() {
    // Generate a random array.
    generate_random_array();

    // Print the unsorted array.
    printf("Unsorted array:\n");
    print_array();

    // Sort the array using the bubble sort algorithm.
    bubble_sort();

    // Print the sorted array.
    printf("Sorted array:\n");
    print_array();

    return 0;
}