//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Define a custom memory allocation function
void* my_malloc(size_t size) {
    // Allocate memory using the standard malloc function
    void* ptr = malloc(size);
    
    // Check if the memory allocation was successful
    if (ptr == NULL) {
        // If the memory allocation failed, print an error message and exit the program
        fprintf(stderr, "Error: could not allocate memory.\n");
        exit(1);
    }
    
    // Return the pointer to the allocated memory
    return ptr;
}

// Define a custom memory deallocation function
void my_free(void* ptr) {
    // Deallocate the memory using the standard free function
    free(ptr);
}

// Define a custom memory allocation and deallocation function pair
typedef struct {
    void* (*malloc)(size_t);
    void (*free)(void*);
} memory_allocator;

// Define a custom memory allocator that uses the my_malloc and my_free functions
memory_allocator custom_allocator = {
    .malloc = my_malloc,
    .free = my_free,
};

// Define a function that allocates and deallocates memory using the custom memory allocator
void* allocate_and_deallocate_memory(size_t size, memory_allocator* allocator) {
    // Allocate memory using the custom memory allocator
    void* ptr = allocator->malloc(size);
    
    // Deallocate the memory using the custom memory allocator
    allocator->free(ptr);
    
    // Return the pointer to the allocated memory
    return ptr;
}

int main() {
    // Allocate memory using the custom memory allocator
    void* ptr = allocate_and_deallocate_memory(100, &custom_allocator);
    
    // Check if the memory allocation was successful
    if (ptr == NULL) {
        // If the memory allocation failed, print an error message and exit the program
        fprintf(stderr, "Error: could not allocate memory.\n");
        exit(1);
    }
    
    // Deallocate the memory using the custom memory allocator
    allocate_and_deallocate_memory(100, &custom_allocator);
    
    return 0;
}