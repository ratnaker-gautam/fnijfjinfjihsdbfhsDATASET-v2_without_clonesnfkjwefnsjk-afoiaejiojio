//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRLEN 1024
#define MAX_MEMORY 4096

typedef struct mem_block {
    void* data;
    size_t size;
    struct mem_block* next;
} mem_block_t;

typedef struct mem_heap {
    mem_block_t* root;
    size_t size;
} mem_heap_t;

void* malloc(size_t size) {
    mem_heap_t* heap = (mem_heap_t*)calloc(1, sizeof(mem_heap_t));
    heap->size = size;

    void* data = calloc(1, size);
    mem_block_t* block = (mem_block_t*)data;
    block->size = size;
    block->next = NULL;

    if (heap->size > MAX_MEMORY) {
        fprintf(stderr, "Memory exhausted! Cannot allocate %zu bytes\n", size);
        return NULL;
    }

    if (heap->root == NULL) {
        heap->root = block;
    } else {
        mem_block_t* current = heap->root;
        while (current->next != NULL) {
            if (current->next->size < block->size) {
                break;
            }
            current = current->next;
        }
        current->next = block;
    }

    return data;
}

void free(void* data) {
    mem_block_t* block = (mem_block_t*)data;
    mem_heap_t* heap = (mem_heap_t*)block->next;

    if (heap == NULL) {
        fprintf(stderr, "Invalid memory block to free\n");
        return;
    }

    if (heap->size > MAX_MEMORY) {
        fprintf(stderr, "Memory exhausted! Cannot free %zu bytes\n", block->size);
        return;
    }

    if (block == heap->root) {
        heap->root = block->next;
    } else {
        mem_block_t* current = heap->root;
        while (current->next != block) {
            current = current->next;
        }
        current->next = block->next;
    }

    free(block);
}

int main() {
    size_t size = 1024;
    void* data = malloc(size);
    if (data == NULL) {
        return 1;
    }

    printf("Memory allocated at %p with size %zu\n", data, size);

    size = 2048;
    void* more_data = malloc(size);
    if (more_data == NULL) {
        return 1;
    }

    printf("More memory allocated at %p with size %zu\n", more_data, size);

    free(data);
    free(more_data);

    return 0;
}