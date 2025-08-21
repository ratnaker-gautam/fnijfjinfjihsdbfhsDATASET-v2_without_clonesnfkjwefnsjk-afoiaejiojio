//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Dynamically allocate an array of integers
int *allocateIntArray(int size) {
    int *array = malloc(size * sizeof(int));

    if (array == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for array.\n");
        exit(1);
    }

    return array;
}

// Free the memory allocated for an array of integers
void freeIntArray(int *array) {
    if (array != NULL) {
        free(array);
    }
}

// Reallocate an array of integers to a new size
int *reallocIntArray(int *array, int newSize) {
    int *newArray = realloc(array, newSize * sizeof(int));

    if (newArray == NULL) {
        fprintf(stderr, "Error: Could not reallocate memory for array.\n");
        exit(1);
    }

    return newArray;
}

// Print an array of integers
void printIntArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    // Allocate an array of 10 integers
    int *array = allocateIntArray(10);

    // Initialize the array with some values
    for (int i = 0; i < 10; i++) {
        array[i] = i;
    }

    // Print the array
    printf("Original array:\n");
    printIntArray(array, 10);

    // Reallocate the array to a new size of 15
    array = reallocIntArray(array, 15);

    // Initialize the new elements in the array
    for (int i = 10; i < 15; i++) {
        array[i] = i + 10;
    }

    // Print the reallocated array
    printf("Reallocated array:\n");
    printIntArray(array, 15);

    // Free the memory allocated for the array
    freeIntArray(array);

    return 0;
}