//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the size of the array
#define ARRAY_SIZE 1000000

// Function to fill the array with random numbers
void fill_array(int arr[]) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to sort the array using bubble sort
void bubble_sort(int arr[]) {
    int n = ARRAY_SIZE;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to print the sorted array
void print_array(int arr[]) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    // Declare the array
    int arr[ARRAY_SIZE];

    // Fill the array with random numbers
    fill_array(arr);

    // Sort the array using bubble sort
    bubble_sort(arr);

    // Print the sorted array
    print_array(arr);

    return 0;
}