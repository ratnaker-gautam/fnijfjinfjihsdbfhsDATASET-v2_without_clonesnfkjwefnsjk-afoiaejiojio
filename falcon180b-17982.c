//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum length of the array
#define MAX_LENGTH 1000

// Function to initialize the array with random numbers
void initialize_array(int arr[], int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to print the array
void print_array(int arr[], int length) {
    for (int i = 0; i < length; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform arithmetic operations on the array
void arithmetic_operations(int arr[], int length) {
    // Add 10 to each element of the array
    for (int i = 0; i < length; i++) {
        arr[i] += 10;
    }

    // Multiply each element of the array by 2
    for (int i = 0; i < length; i++) {
        arr[i] *= 2;
    }

    // Subtract 5 from each element of the array
    for (int i = 0; i < length; i++) {
        arr[i] -= 5;
    }

    // Divide each element of the array by 3
    for (int i = 0; i < length; i++) {
        arr[i] /= 3;
    }
}

int main() {
    // Initialize the array with random numbers
    int arr[MAX_LENGTH];
    int length = rand() % MAX_LENGTH + 1;
    initialize_array(arr, length);

    // Print the original array
    printf("Original array:\n");
    print_array(arr, length);

    // Perform arithmetic operations on the array
    arithmetic_operations(arr, length);

    // Print the modified array
    printf("Modified array:\n");
    print_array(arr, length);

    return 0;
}