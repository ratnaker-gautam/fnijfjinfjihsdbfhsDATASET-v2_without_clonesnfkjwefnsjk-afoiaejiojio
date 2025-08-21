//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: enthusiastic
#include <stdlib.h>
#include <stdio.h>

// Dynamic memory allocation and deallocation
void memory_management_example() {
    // Allocate memory for an array of 10 integers
    int *array = (int *)malloc(10 * sizeof(int));
    if (array == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    // Initialize the array with some values
    for (int i = 0; i < 10; i++) {
        array[i] = i + 1;
    }

    // Print the array
    printf("Array: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Reallocate the array to hold 15 integers
    array = (int *)realloc(array, 15 * sizeof(int));
    if (array == NULL) {
        printf("Memory reallocation failed!\n");
        return;
    }

    // Initialize the new elements of the array
    for (int i = 10; i < 15; i++) {
        array[i] = i + 1;
    }

    // Print the expanded array
    printf("Expanded array: ");
    for (int i = 0; i < 15; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Free the allocated memory
    free(array);
    printf("Memory freed!\n");
}

int main() {
    memory_management_example();
    return 0;
}