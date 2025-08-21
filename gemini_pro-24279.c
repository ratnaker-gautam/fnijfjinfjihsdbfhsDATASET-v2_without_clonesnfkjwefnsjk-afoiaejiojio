//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: configurable
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

// Custom memory management configuration.

#define MEMORY_BLOCK_SIZE (4 * 1024)
#define MEMORY_BLOCK_COUNT (1000)

typedef struct memory_block_header {
    size_t size;
    struct memory_block_header *next;
} memory_block_header;

static memory_block_header *free_list_head;

// Custom memory management functions.

void *malloc(size_t size) {
    if (size > MEMORY_BLOCK_SIZE) {
        // Handle large allocations separately.
        return NULL;
    }

    // Check if there is a free block of sufficient size.

    memory_block_header *block_header = free_list_head;
    while (block_header != NULL) {
        if (block_header->size >= size) {
            break;
        }
        block_header = block_header->next;
    }

    // If no free block is found, allocate a new one.

    if (block_header == NULL) {
        block_header = (memory_block_header *)malloc(sizeof(memory_block_header) + MEMORY_BLOCK_SIZE);
        if (block_header == NULL) {
            return NULL;
        }
        block_header->size = MEMORY_BLOCK_SIZE;
        block_header->next = NULL;
    }

    // Split the block if necessary.

    if (block_header->size > size) {
        memory_block_header *new_block_header = (memory_block_header *)((uint8_t *)block_header + sizeof(memory_block_header) + size);
        new_block_header->size = block_header->size - sizeof(memory_block_header) - size;
        new_block_header->next = block_header->next;
        block_header->size = size;
        block_header->next = new_block_header;
    }

    // Remove the block from the free list.

    if (block_header == free_list_head) {
        free_list_head = block_header->next;
    } else {
        memory_block_header *prev_block_header = free_list_head;
        while (prev_block_header->next != block_header) {
            prev_block_header = prev_block_header->next;
        }
        prev_block_header->next = block_header->next;
    }

    // Return the pointer to the allocated memory.

    return (uint8_t *)block_header + sizeof(memory_block_header);
}

void free(void *ptr) {
    if (ptr == NULL) {
        return;
    }

    // Get the header of the block to be freed.

    memory_block_header *block_header = (memory_block_header *)((uint8_t *)ptr - sizeof(memory_block_header));

    // Insert the block into the free list.

    block_header->next = free_list_head;
    free_list_head = block_header;
}

// Custom memory management initialization.

void memory_management_init() {
    // Allocate the initial pool of memory blocks.

    free_list_head = (memory_block_header *)malloc(sizeof(memory_block_header) * MEMORY_BLOCK_COUNT);
    if (free_list_head == NULL) {
        exit(1);
    }

    // Initialize the free list.

    for (int i = 0; i < MEMORY_BLOCK_COUNT - 1; i++) {
        free_list_head[i].size = MEMORY_BLOCK_SIZE;
        free_list_head[i].next = &free_list_head[i + 1];
    }
    free_list_head[MEMORY_BLOCK_COUNT - 1].size = MEMORY_BLOCK_SIZE;
    free_list_head[MEMORY_BLOCK_COUNT - 1].next = NULL;
}

// Main function.

int main() {
    // Initialize the custom memory management.

    memory_management_init();

    // Allocate and free memory using the custom functions.

    int *ptr1 = (int *)malloc(sizeof(int));
    *ptr1 = 42;
    printf("%d\n", *ptr1);
    free(ptr1);

    return 0;
}