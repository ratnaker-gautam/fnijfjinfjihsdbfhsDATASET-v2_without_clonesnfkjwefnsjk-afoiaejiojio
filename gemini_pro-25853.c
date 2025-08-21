//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Create a custom memory allocator
void* my_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Error: Out of memory.\n");
        exit(1);
    }
    return ptr;
}

// Create a custom memory deallocator
void my_free(void* ptr) {
    if (ptr != NULL) {
        free(ptr);
    }
}

// Create a custom memory reallocator
void* my_realloc(void* ptr, size_t size) {
    void* new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        fprintf(stderr, "Error: Out of memory.\n");
        exit(1);
    }
    return new_ptr;
}

// Example usage
int main() {
    // Allocate memory for a string
    char* str = (char*)my_malloc(100);

    // Copy a string into the allocated memory
    strcpy(str, "Hello, world!");

    // Print the string
    printf("%s\n", str);

    // Reallocate memory for the string to a larger size
    str = (char*)my_realloc(str, 200);

    // Append more data to the string
    strcat(str, " This is a longer string.");

    // Print the longer string
    printf("%s\n", str);

    // Free the allocated memory
    my_free(str);

    return 0;
}