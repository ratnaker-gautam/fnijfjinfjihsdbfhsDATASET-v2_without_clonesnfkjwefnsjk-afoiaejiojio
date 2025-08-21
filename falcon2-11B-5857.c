//Falcon2-11B DATASET v1.0 Category: Memory management ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Define a function to print a message
void printMessage(char* message) {
    printf("%s\n", message);
}

// Define a function to allocate memory for an array of integers
int* allocateMemory(int size) {
    int* ptr = (int*)malloc(size * sizeof(int));
    if (ptr == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory\n");
        exit(1);
    }
    return ptr;
}

// Define a function to free memory for an array of integers
void freeMemory(int* ptr) {
    free(ptr);
}

// Define a function to print an array of integers
void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    // Allocate memory for an array of integers
    int size = 5;
    int* arr = allocateMemory(size);
    if (arr == NULL) {
        return 1; // Exit with error code 1
    }

    // Print a message
    printMessage("Memory allocated successfully!");

    // Fill the array with values
    for (int i = 0; i < size; i++) {
        arr[i] = i + 1;
    }

    // Print the array
    printArray(arr, size);

    // Free memory
    freeMemory(arr);

    // Print a message
    printMessage("Memory freed successfully!");

    return 0;
}