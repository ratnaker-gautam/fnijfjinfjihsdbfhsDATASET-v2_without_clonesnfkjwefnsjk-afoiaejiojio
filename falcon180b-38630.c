//Falcon-180B DATASET v1.0 Category: Error handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of integers that can be stored in the array
#define MAX_SIZE 100

// Function to check if the array is full
int is_full(int arr[], int size) {
    if (size == MAX_SIZE) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if the array is empty
int is_empty(int arr[], int size) {
    if (size == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to add an integer to the end of the array
void push(int arr[], int size, int num) {
    if (is_full(arr, size)) {
        printf("Error: Array is full.\n");
        exit(1);
    } else {
        arr[size] = num;
        size++;
    }
}

// Function to remove and return the last integer in the array
int pop(int arr[], int size) {
    if (is_empty(arr, size)) {
        printf("Error: Array is empty.\n");
        exit(1);
    } else {
        int num = arr[size - 1];
        size--;
        return num;
    }
}

// Function to print the contents of the array
void print_array(int arr[], int size) {
    if (is_empty(arr, size)) {
        printf("Array is empty.\n");
    } else {
        printf("Array contents:\n");
        for (int i = 0; i < size; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    }
}

int main() {
    int arr[MAX_SIZE];
    int size = 0;

    // Initialize the array with some values
    push(arr, size, 10);
    push(arr, size, 20);
    push(arr, size, 30);

    // Print the contents of the array
    print_array(arr, size);

    // Remove some values from the array
    pop(arr, size);
    pop(arr, size);

    // Print the contents of the array again
    print_array(arr, size);

    // Attempt to remove more values than are in the array
    pop(arr, size);
    pop(arr, size);
    pop(arr, size);
    pop(arr, size);

    // Print the contents of the array one last time
    print_array(arr, size);

    return 0;
}