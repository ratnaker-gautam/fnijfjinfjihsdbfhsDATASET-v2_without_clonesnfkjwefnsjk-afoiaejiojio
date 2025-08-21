//Code Llama-13B DATASET v1.0 Category: Memory management ; Style: all-encompassing
/*
 * C Memory Management Example Program
 *
 * This program demonstrates how to use malloc, calloc, and realloc to allocate,
 * manage, and deallocate memory in C.
 */

#include <stdio.h>
#include <stdlib.h>

int main() {
    // Allocate memory for a 10-element array of integers
    int *arr = malloc(10 * sizeof(int));

    // Check if the memory was successfully allocated
    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Initialize the array with values
    for (int i = 0; i < 10; i++) {
        arr[i] = i + 1;
    }

    // Print the array elements
    printf("Initial array:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Reallocate the array to make it 20 elements long
    arr = realloc(arr, 20 * sizeof(int));

    // Check if the memory was successfully reallocated
    if (arr == NULL) {
        printf("Memory reallocation failed!\n");
        return 1;
    }

    // Initialize the new array elements with values
    for (int i = 10; i < 20; i++) {
        arr[i] = i + 1;
    }

    // Print the new array elements
    printf("New array:\n");
    for (int i = 0; i < 20; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Deallocate the array
    free(arr);

    return 0;
}