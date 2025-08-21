//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the structure of each node in the array
typedef struct {
    int data;
    int index;
} node;

// Function to generate a random number between 0 and MAX_SIZE
int generateRandomNumber() {
    return rand() % MAX_SIZE;
}

// Function to print the array in a funny style
void printArray(node arr[], int size) {
    printf("Here's your funny array:\n");
    for (int i = 0; i < size; i++) {
        printf("Element %d has the value %d and is feeling quite %s today.\n", i, arr[i].data, (arr[i].data % 2 == 0)? "happy" : "grumpy");
    }
}

// Function to sort the array in ascending order
void sortArray(node arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (arr[i].data > arr[j].data) {
                node temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// Function to search for a specific value in the array
int searchArray(node arr[], int size, int value) {
    for (int i = 0; i < size; i++) {
        if (arr[i].data == value) {
            return i;
        }
    }
    return -1;
}

// Main function
int main() {
    srand(time(0)); // Initialize the random number generator with the current time

    // Create an array of size MAX_SIZE
    node arr[MAX_SIZE];

    // Fill the array with random values
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = generateRandomNumber();
        arr[i].index = i;
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    printArray(arr, MAX_SIZE);

    // Sort the array in ascending order
    sortArray(arr, MAX_SIZE);

    // Print the sorted array
    printf("\nSorted array:\n");
    printArray(arr, MAX_SIZE);

    // Search for a specific value in the array
    int valueToSearch = 42;
    int index = searchArray(arr, MAX_SIZE, valueToSearch);

    if (index == -1) {
        printf("\nValue not found in the array.\n");
    } else {
        printf("\nValue found at index %d.\n", index);
    }

    return 0;
}