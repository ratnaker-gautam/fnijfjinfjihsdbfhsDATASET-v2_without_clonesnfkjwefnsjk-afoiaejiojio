//Code Llama-13B DATASET v1.0 Category: Memory management ; Style: cheerful
/*
 * Unique C Memory Management Example Program in a Cheerful Style
 *
 * This program demonstrates how to use dynamic memory allocation and
 * deallocation in C.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to allocate memory for a string
char *allocate_string(int size) {
    char *str = malloc(size * sizeof(char));
    if (str == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    return str;
}

// Function to free memory allocated for a string
void free_string(char *str) {
    free(str);
}

int main() {
    // Allocate memory for a string
    char *str = allocate_string(100);

    // Print the memory address of the string
    printf("Memory address of the string: %p\n", str);

    // Print the string
    printf("String: %s\n", str);

    // Change the value of the string
    strcpy(str, "Hello, World!");

    // Print the new value of the string
    printf("New value of the string: %s\n", str);

    // Free the memory allocated for the string
    free_string(str);

    // Print the memory address of the string again
    printf("Memory address of the string after freeing: %p\n", str);

    return 0;
}