//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the structure of each element in the array
typedef struct {
    int value;
    char* name;
} Element;

// Function to initialize the array with random values
void initArray(Element* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i].value = rand() % 100;
        arr[i].name = (char*) malloc(10 * sizeof(char));
        sprintf(arr[i].name, "Element%d", i);
    }
}

// Function to print the contents of the array
void printArray(Element* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d: %s\n", arr[i].value, arr[i].name);
    }
}

// Function to search for an element in the array
int search(Element* arr, int size, int value) {
    for (int i = 0; i < size; i++) {
        if (arr[i].value == value) {
            return i;
        }
    }
    return -1;
}

// Main function
int main() {
    // Initialize the array with random values
    Element arr[MAX_SIZE];
    initArray(arr, MAX_SIZE);

    // Print the contents of the array
    printf("Initial array:\n");
    printArray(arr, MAX_SIZE);

    // Search for an element in the array
    int index = search(arr, MAX_SIZE, 42);
    if (index!= -1) {
        printf("Element found at index %d\n", index);
    } else {
        printf("Element not found\n");
    }

    return 0;
}