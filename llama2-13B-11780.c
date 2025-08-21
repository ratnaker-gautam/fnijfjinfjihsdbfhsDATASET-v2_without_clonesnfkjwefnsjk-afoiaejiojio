//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEMORY_POOL_SIZE 1000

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

    if (memory_pool == NULL) {
        memory_pool = (memory_block_t*) malloc(MEMORY_POOL_SIZE);
        if (memory_pool == NULL) {
            return NULL;
        }
    }

    memory_block_t* new_block = (memory_block_t*) malloc(size);
    if (new_block == NULL) {
        return NULL;
    }

    new_block->data = malloc(size);
    if (new_block->data == NULL) {
        free(new_block);
        return NULL;
    }

    new_block->size = size;
    new_block->next = NULL;

    if (memory_pool->next == NULL) {
        memory_pool->next = new_block;
    } else {
        memory_pool->next->next = new_block;
    }

    return new_block->data;
}

void free_memory(void* memory) {
    memory_block_t* block = (memory_block_t*) memory;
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
    void* p1 = alloc_memory(10);
    void* p2 = alloc_memory(20);
    void* p3 = alloc_memory(30);

    printf("p1 = %p\n", p1);
    printf("p2 = %p\n", p2);
    printf("p3 = %p\n", p3);

    free_memory(p1);
    free_memory(p2);
    free_memory(p3);

    return 0;
}