//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom memory allocation function
void* my_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Error: malloc failed to allocate memory of size %zu.\n", size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

// Custom memory deallocation function
void my_free(void* ptr) {
    if (ptr == NULL) {
        fprintf(stderr, "Error: my_free cannot deallocate a NULL pointer.\n");
        exit(EXIT_FAILURE);
    }
    free(ptr);
}

// Custom memory reallocation function
void* my_realloc(void* ptr, size_t size) {
    void* new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        fprintf(stderr, "Error: realloc failed to allocate memory of size %zu.\n", size);
        exit(EXIT_FAILURE);
    }
    return new_ptr;
}

// Example usage:
int main() {
    // Allocate memory for an integer
    int* num = my_malloc(sizeof(int));
    *num = 42;

    // Print the value of the integer
    printf("The integer is: %d\n", *num);

    // Reallocate memory for the integer to a larger size
    num = my_realloc(num, sizeof(int) * 2);
    *num = 84;

    // Print the value of the integer again
    printf("The new integer is: %d\n", *num);

    // Deallocate the memory
    my_free(num);

    return 0;
}