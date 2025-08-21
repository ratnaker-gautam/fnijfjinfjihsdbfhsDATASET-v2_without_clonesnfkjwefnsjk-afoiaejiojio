//Falcon-180B DATASET v1.0 Category: Memory management ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to allocate memory recursively
void* recursive_malloc(size_t size) {
    if (size <= 0) {
        printf("Error: Invalid size\n");
        return NULL;
    }

    // Allocate memory using malloc
    void* ptr = malloc(size);

    // Check if allocation was successful
    if (ptr == NULL) {
        printf("Error: Out of memory\n");
        return NULL;
    }

    // Initialize memory to zero
    memset(ptr, 0, size);

    return ptr;
}

// Function to free memory recursively
void recursive_free(void* ptr) {
    if (ptr == NULL) {
        printf("Error: Invalid pointer\n");
        return;
    }

    // Free memory using free
    free(ptr);
}

// Recursive function to print a string in reverse order
void print_reverse(char* str) {
    if (str == NULL) {
        printf("Error: Invalid string\n");
        return;
    }

    // Base case: string is empty or contains only one character
    if (strlen(str) <= 1) {
        printf("%s", str);
        return;
    }

    // Recursive case: print the rest of the string in reverse order
    printf("%c", str[strlen(str) - 1]);
    print_reverse(str + strlen(str) - 2);
}

int main() {
    // Allocate memory for a string using recursive_malloc
    char* str = recursive_malloc(50);

    // Check if allocation was successful
    if (str == NULL) {
        return 1;
    }

    // Set the string to a value
    strcpy(str, "Hello, world!");

    // Print the string in reverse order using print_reverse
    print_reverse(str);

    // Free memory for the string using recursive_free
    recursive_free(str);

    return 0;
}