//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

// A custom memory management system that uses a buddy allocator.
// This example allocates and frees memory in blocks of 2^n bytes, where n is a power of 2.
// It maintains a free list for each block size, and when a block is freed, it is merged with its adjacent free blocks to form a larger free block.
// When a block is allocated, it is split into two smaller blocks if the requested size is less than the block size.

// A node in the free list.
typedef struct free_node {
    struct free_node *next;
    size_t size;
} free_node;

// The free list for each block size.
free_node *free_list[64];

// Initialize the free list.
void init_free_list() {
    for (int i = 0; i < 64; i++) {
        free_list[i] = NULL;
    }
}

// Allocate a block of memory of the given size.
void *my_malloc(size_t size) {
    // Find the smallest block size that is at least as large as the requested size.
    int order = 0;
    while ((1 << order) < size) {
        order++;
    }

    // Get a block from the free list.
    free_node *node = free_list[order];
    if (node == NULL) {
        // If there are no free blocks of the requested size, allocate a new block.
        node = (free_node *)malloc(1 << order);
        node->next = NULL;
        node->size = 1 << order;
    } else {
        // Remove the block from the free list.
        free_list[order] = node->next;
    }

    // If the block is larger than the requested size, split it into two smaller blocks.
    if (node->size > size) {
        free_node *new_node = (free_node *)((char *)node + size);
        new_node->next = free_list[order - 1];
        free_list[order - 1] = new_node;
        new_node->size = node->size - size;
        node->size = size;
    }

    // Return the address of the allocated block.
    return (void *)node;
}

// Free a block of memory.
void my_free(void *ptr) {
    // Get the size of the block.
    size_t size = *(size_t *)ptr;

    // Find the order of the block.
    int order = 0;
    while ((1 << order) < size) {
        order++;
    }

    // Insert the block into the free list.
    free_node *node = (free_node *)ptr;
    node->next = free_list[order];
    free_list[order] = node;

    // Merge the block with its adjacent free blocks.
    free_node *prev = NULL;
    free_node *next = free_list[order];
    while (next != NULL) {
        if ((char *)node + node->size == (char *)next) {
            node->size += next->size;
            node->next = next->next;
            if (prev != NULL) {
                prev->next = node;
            } else {
                free_list[order] = node;
            }
        } else {
            prev = node;
            node = next;
        }
        next = node->next;
    }
}

// Test the memory management system.
int main() {
    init_free_list();

    int *a = (int *)my_malloc(sizeof(int));
    *a = 5;
    printf("a = %d\n", *a);

    int *b = (int *)my_malloc(sizeof(int));
    *b = 10;
    printf("b = %d\n", *b);

    my_free(a);
    my_free(b);

    return 0;
}