//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MEMORY 1024
#define BLOCK_SIZE 32

typedef struct memory_block {
    void* data;
    size_t size;
    struct memory_block* next;
} memory_block_t;

memory_block_t* memory_pool = NULL;

void* alloc_memory(size_t size) {
    if (size == 0) {
        return NULL;
    }

    memory_block_t* new_block = (memory_block_t*) malloc(sizeof(memory_block_t));
    new_block->data = malloc(size);
    new_block->size = size;
    new_block->next = NULL;

    if (memory_pool == NULL) {
        memory_pool = new_block;
    } else {
        memory_pool->next = new_block;
    }

    return new_block->data;
}

void free_memory(void* data) {
    memory_block_t* block = (memory_block_t*) data;
    if (block == NULL) {
        return;
    }

    if (block == memory_pool) {
        memory_pool = block->next;
    }

    free(block->data);
    free(block);
}

int main() {
    srand(time(NULL));

    // Allocate memory blocks of different sizes
    void* block1 = alloc_memory(rand() % 100 + 10);
    void* block2 = alloc_memory(rand() % 100 + 20);
    void* block3 = alloc_memory(rand() % 100 + 30);

    // Free memory blocks
    free_memory(block1);
    free_memory(block2);
    free_memory(block3);

    // Allocate a large memory block
    void* large_block = alloc_memory(1000);

    // Free the large memory block
    free_memory(large_block);

    // Check if all memory blocks have been freed
    for (memory_block_t* block = memory_pool; block != NULL; block = block->next) {
        if (block->data != NULL) {
            printf("Memory block not freed: %p\n", block->data);
            return 1;
        }
    }

    return 0;
}