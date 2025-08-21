//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

// Define a custom memory allocator
void *my_malloc(size_t size) {
    // Allocate memory from the system
    void *ptr = malloc(size);

    // Check if allocation was successful
    if (ptr == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory!\n");
        exit(1);
    }

    // Return the allocated memory
    return ptr;
}

// Define a custom memory deallocator
void my_free(void *ptr) {
    // Free the memory back to the system
    free(ptr);
}

// Define a custom memory reallocator
void *my_realloc(void *ptr, size_t size) {
    // Reallocate memory from the system
    void *new_ptr = realloc(ptr, size);

    // Check if reallocation was successful
    if (new_ptr == NULL) {
        fprintf(stderr, "Error: Failed to reallocate memory!\n");
        exit(1);
    }

    // Return the reallocated memory
    return new_ptr;
}

// Main function
int main() {
    // Allocate memory using our custom allocator
    int *arr = (int *)my_malloc(10 * sizeof(int));

    // Initialize the array
    for (int i = 0; i < 10; i++) {
        arr[i] = i;
    }

    // Print the array
    printf("Printing array:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Reallocate memory using our custom reallocator
    arr = (int *)my_realloc(arr, 20 * sizeof(int));

    // Initialize the new part of the array
    for (int i = 10; i < 20; i++) {
        arr[i] = i;
    }

    // Print the reallocated array
    printf("Printing reallocated array:\n");
    for (int i = 0; i < 20; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Free the memory using our custom deallocator
    my_free(arr);

    return 0;
}