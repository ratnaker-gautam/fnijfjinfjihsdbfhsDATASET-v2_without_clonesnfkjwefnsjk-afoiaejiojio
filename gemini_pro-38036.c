//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Define a custom memory allocator
void *my_malloc(size_t size) {
    // Allocate memory using the system's malloc function
    void *ptr = malloc(size);

    // Check if the memory allocation was successful
    if (ptr == NULL) {
        // If the memory allocation failed, print an error message and exit the program
        fprintf(stderr, "Error: Could not allocate memory\n");
        exit(1);
    }

    // Return the pointer to the allocated memory
    return ptr;
}

// Define a custom memory deallocator
void my_free(void *ptr) {
    // Deallocate the memory using the system's free function
    free(ptr);
}

// Define a custom memory reallocator
void *my_realloc(void *ptr, size_t size) {
    // Reallocate memory using the system's realloc function
    void *new_ptr = realloc(ptr, size);

    // Check if the memory reallocation was successful
    if (new_ptr == NULL) {
        // If the memory reallocation failed, print an error message and exit the program
        fprintf(stderr, "Error: Could not reallocate memory\n");
        exit(1);
    }

    // Return the pointer to the reallocated memory
    return new_ptr;
}

// Example usage of the custom memory management functions
int main() {
    // Allocate memory for a variable
    int *var = my_malloc(sizeof(int));

    // Set the value of the variable
    *var = 10;

    // Reallocate memory for the variable to a larger size
    var = my_realloc(var, sizeof(int) * 2);

    // Set the second value of the variable
    var[1] = 20;

    // Print the values of the variable
    printf("var[0] = %d\n", var[0]);
    printf("var[1] = %d\n", var[1]);

    // Deallocate the memory for the variable
    my_free(var);

    return 0;
}