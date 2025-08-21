//Falcon-180B DATASET v1.0 Category: Error handling ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function prototypes
void add_element(int* arr, int size, int element);
void remove_element(int* arr, int size, int element);
void display_array(int* arr, int size);

int main() {
    int arr[MAX_SIZE] = {0};
    int size = 0;

    // Initialize the array with some elements
    add_element(arr, size, 10);
    add_element(arr, size, 20);
    add_element(arr, size, 30);
    add_element(arr, size, 40);

    // Display the array
    printf("Array: ");
    display_array(arr, size);
    printf("\n");

    // Remove an element
    remove_element(arr, size, 20);

    // Display the array again
    printf("Array after removing 20: ");
    display_array(arr, size);
    printf("\n");

    // Try to remove a non-existent element
    remove_element(arr, size, 50);

    // Display the array again
    printf("Array after trying to remove 50: ");
    display_array(arr, size);
    printf("\n");

    return 0;
}

// Function to add an element to the array
void add_element(int* arr, int size, int element) {
    if (size >= MAX_SIZE) {
        printf("Error: Array is full. Cannot add element.\n");
        return;
    }

    arr[size] = element;
    size++;
}

// Function to remove an element from the array
void remove_element(int* arr, int size, int element) {
    int i;

    for (i = 0; i < size; i++) {
        if (arr[i] == element) {
            arr[i] = 0;
            size--;
            return;
        }
    }

    printf("Error: Element not found in the array.\n");
}

// Function to display the array
void display_array(int* arr, int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
}