//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMORY_BLOCK_SIZE 1024
#define MIN_MEMORY_BLOCK_SIZE 64

typedef struct memory_block {
    void* data;
    size_t size;
    struct memory_block* next;
} memory_block_t;

memory_block_t* memory_pool = NULL;

void* alloc_memory(size_t size) {
    if (size > MAX_MEMORY_BLOCK_SIZE || size < MIN_MEMORY_BLOCK_SIZE) {
        printf("Invalid memory size requested. Size must be between %zu and %zu\n", MIN_MEMORY_BLOCK_SIZE, MAX_MEMORY_BLOCK_SIZE);
        return NULL;
    }

    if (memory_pool == NULL) {
        memory_pool = (memory_block_t*)calloc(1, sizeof(memory_block_t));
        if (memory_pool == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
    }

    memory_block_t* new_block = (memory_block_t*)calloc(1, sizeof(memory_block_t));
    if (new_block == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }

    new_block->data = calloc(1, size);
    if (new_block->data == NULL) {
        printf("Memory allocation failed\n");
        free(new_block);
        return NULL;
    }

    new_block->size = size;
    new_block->next = memory_pool;
    memory_pool = new_block;

    return new_block->data;
}

void dealloc_memory(void* memory) {
    memory_block_t* current = memory_pool;
    memory_block_t* previous = NULL;

    while (current != NULL) {
        if (current == memory) {
            if (previous == NULL) {
                memory_pool = current->next;
            } else {
                previous->next = current->next;
            }

            free(current->data);
            free(current);
            return;
        }

        previous = current;
        current = current->next;
    }
}

int main() {
    void* data1 = alloc_memory(100);
    void* data2 = alloc_memory(200);
    void* data3 = alloc_memory(300);

    dealloc_memory(data1);
    dealloc_memory(data2);
    dealloc_memory(data3);

    return 0;
}