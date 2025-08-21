//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: Linus Torvalds
// Linus Torvalds style C memory management example

#include <stdio.h>
#include <stdlib.h>

// Allocate memory using malloc()
void *my_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Error: malloc() failed to allocate %zu bytes\n", size);
        exit(1);
    }
    return ptr;
}

// Free memory using free()
void my_free(void *ptr) {
    if (ptr != NULL) {
        free(ptr);
    }
}

// Reallocate memory using realloc()
void *my_realloc(void *ptr, size_t size) {
    void *new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        fprintf(stderr, "Error: realloc() failed to reallocate %zu bytes\n", size);
        exit(1);
    }
    return new_ptr;
}

// Example usage
int main() {
    // Allocate memory for an array of 10 integers
    int *array = my_malloc(10 * sizeof(int));

    // Initialize the array with values
    for (int i = 0; i < 10; i++) {
        array[i] = i;
    }

    // Print the array
    printf("Array: [");
    for (int i = 0; i < 10; i++) {
        printf(" %d", array[i]);
    }
    printf(" ]\n");

    // Reallocate memory for the array to increase its size to 20 integers
    array = my_realloc(array, 20 * sizeof(int));

    // Initialize the new elements of the array with values
    for (int i = 10; i < 20; i++) {
        array[i] = i;
    }

    // Print the array
    printf("Array: [");
    for (int i = 0; i < 20; i++) {
        printf(" %d", array[i]);
    }
    printf(" ]\n");

    // Free the allocated memory
    my_free(array);

    return 0;
}