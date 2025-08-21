//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Custom memory allocator that returns the address of the allocated memory
void *my_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        perror("Error in memory allocation");
        exit(1);
    }
    return ptr;
}

// Custom memory deallocator that frees the memory pointed to by the given pointer
void my_free(void *ptr) {
    free(ptr);
}

// Custom memory reallocator that reallocates the memory pointed to by the given pointer
void *my_realloc(void *ptr, size_t new_size) {
    void *new_ptr = realloc(ptr, new_size);
    if (new_ptr == NULL) {
        perror("Error in memory reallocation");
        exit(1);
    }
    return new_ptr;
}

// Custom memory management function that simulates the behavior of the malloc() function
void *my_custom_malloc(size_t size) {
    // Allocate memory using my_malloc()
    void *ptr = my_malloc(size);

    // Initialize the memory to zeros
    memset(ptr, 0, size);

    // Return the pointer to the allocated memory
    return ptr;
}

int main() {
    // Allocate memory using my_custom_malloc()
    int *ptr = (int *)my_custom_malloc(sizeof(int));

    // Use the allocated memory
    *ptr = 42;
    printf("The value of ptr is: %d\n", *ptr);

    // Reallocate memory using my_realloc()
    ptr = (int *)my_realloc(ptr, sizeof(int) * 2);

    // Use the reallocated memory
    ptr[1] = 24;
    printf("The values of ptr are: %d, %d\n", ptr[0], ptr[1]);

    // Free the allocated memory using my_free()
    my_free(ptr);

    return 0;
}