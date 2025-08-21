//Falcon2-11B DATASET v1.0 Category: Memory management ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

// Define the structure for a memory block
typedef struct memory_block {
    void* data;
    struct memory_block* next;
} memory_block;

// Function to allocate memory of size'size'
memory_block* allocate_memory(size_t size) {
    memory_block* new_block = (memory_block*) malloc(sizeof(memory_block));
    if (!new_block) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    new_block->data = malloc(size);
    if (!new_block->data) {
        fprintf(stderr, "Memory allocation failed\n");
        free(new_block);
        return NULL;
    }

    new_block->next = NULL;
    return new_block;
}

// Function to free memory block
void free_memory(memory_block* block) {
    if (block) {
        free(block->data);
        free(block);
    }
}

// Function to print the memory blocks
void print_memory_blocks(memory_block* head) {
    memory_block* current = head;
    while (current) {
        printf("Data: %p, Size: %lu, Next: %p\n", current->data, current->data? current->data : 0, current->next);
        current = current->next;
    }
}

int main() {
    // Create the head of the linked list
    memory_block* head = NULL;

    // Allocate memory blocks
    memory_block* block1 = allocate_memory(1024);
    memory_block* block2 = allocate_memory(2048);
    memory_block* block3 = allocate_memory(4096);

    // Print the memory blocks
    printf("Memory Blocks:\n");
    print_memory_blocks(head);

    // Free memory blocks
    free_memory(block1);
    free_memory(block2);
    free_memory(block3);

    // Print the memory blocks after freeing
    printf("\nMemory Blocks (after freeing):\n");
    print_memory_blocks(head);

    return 0;
}