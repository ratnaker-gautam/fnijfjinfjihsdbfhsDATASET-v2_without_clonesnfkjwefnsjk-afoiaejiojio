//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A custom memory manager that uses a simple linked list to track allocated memory
typedef struct memory_block {
    size_t size;
    void *ptr;
    struct memory_block *next;
} memory_block;

// The head of the linked list of allocated memory blocks
memory_block *memory_head = NULL;

// Allocate memory using the custom memory manager
void *my_malloc(size_t size) {
    // Allocate a new memory block
    memory_block *new_block = malloc(sizeof(memory_block));
    if (new_block == NULL) {
        return NULL;
    }

    // Initialize the new memory block
    new_block->size = size;
    new_block->ptr = malloc(size);
    if (new_block->ptr == NULL) {
        free(new_block);
        return NULL;
    }

    // Add the new memory block to the linked list
    new_block->next = memory_head;
    memory_head = new_block;

    // Return a pointer to the allocated memory
    return new_block->ptr;
}

// Free memory using the custom memory manager
void my_free(void *ptr) {
    // Find the memory block corresponding to the given pointer
    memory_block *prev_block = NULL;
    memory_block *curr_block = memory_head;
    while (curr_block != NULL && curr_block->ptr != ptr) {
        prev_block = curr_block;
        curr_block = curr_block->next;
    }

    // If the memory block was not found, return
    if (curr_block == NULL) {
        return;
    }

    // Remove the memory block from the linked list
    if (prev_block == NULL) {
        memory_head = curr_block->next;
    } else {
        prev_block->next = curr_block->next;
    }

    // Free the memory block
    free(curr_block->ptr);
    free(curr_block);
}

// A simple example of using the custom memory manager
int main() {
    // Allocate some memory using the custom memory manager
    int *array = my_malloc(10 * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Could not allocate memory\n");
        return EXIT_FAILURE;
    }

    // Initialize the array
    for (int i = 0; i < 10; i++) {
        array[i] = i;
    }

    // Print the array
    for (int i = 0; i < 10; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Free the memory using the custom memory manager
    my_free(array);

    return EXIT_SUCCESS;
}