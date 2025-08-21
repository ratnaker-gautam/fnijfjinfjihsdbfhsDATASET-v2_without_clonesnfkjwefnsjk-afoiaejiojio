//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MEMORY 4096
#define MEMORY_INCREMENT 128

typedef struct memory_block {
    void* data;
    size_t size;
    struct memory_block* next;
} memory_block_t;

memory_block_t* memory_pool = NULL;
size_t total_memory_used = 0;

void* malloc(size_t size) {
    if (size == 0) {
        return NULL;
    }

    memory_block_t* new_block = (memory_block_t*) malloc(sizeof(memory_block_t));
    new_block->data = NULL;
    new_block->size = size;
    new_block->next = NULL;

    if (memory_pool == NULL) {
        memory_pool = new_block;
    } else {
        memory_block_t* current = memory_pool;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_block;
    }

    total_memory_used += size;
    return new_block->data;
}

void free(void* data) {
    memory_block_t* block = (memory_block_t*) data;
    if (block == NULL) {
        return;
    }

    if (block == memory_pool) {
        memory_pool = block->next;
    } else {
        memory_block_t* current = memory_pool;
        while (current->next != block) {
            current = current->next;
        }
        current->next = block->next;
    }

    total_memory_used -= block->size;
    free(block->data);
    free(block);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 1000; i++) {
        size_t size = rand() % 1000 + 1;
        void* data = malloc(size);
        memset(data, i % 2 ? 'a' : 'b', size);

        printf("Allocated %zu bytes at address %p\n", size, data);

        sleep(rand() % 1000 + 1);

        free(data);
    }

    printf("Total memory used: %zu bytes\n", total_memory_used);

    return 0;
}