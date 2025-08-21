//Falcon-180B DATASET v1.0 Category: Memory management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to hold data and size
typedef struct {
    void *data;
    size_t size;
} memory_block_t;

// Initialize the memory pool with a fixed size
#define MEMORY_POOL_SIZE 1000000
static char memory_pool[MEMORY_POOL_SIZE];
static size_t used_memory = 0;

// Allocate a new memory block
void *allocate_memory(size_t size) {
    if (used_memory + size > MEMORY_POOL_SIZE) {
        printf("Out of memory!\n");
        exit(1);
    }

    memory_block_t *block = (memory_block_t *) &memory_pool[used_memory];
    block->data = &memory_pool[used_memory + sizeof(memory_block_t)];
    block->size = size;

    used_memory += size + sizeof(memory_block_t);

    return block->data;
}

// Free a memory block
void free_memory(void *ptr) {
    if (ptr < &memory_pool[0] || ptr >= &memory_pool[MEMORY_POOL_SIZE]) {
        printf("Invalid pointer!\n");
        exit(1);
    }

    memory_block_t *block = (memory_block_t *) ((char *) ptr - sizeof(memory_block_t));

    used_memory -= block->size + sizeof(memory_block_t);
}

// Main function to test memory allocation and deallocation
int main() {
    char *str1 = allocate_memory(10);
    strcpy(str1, "Hello");

    char *str2 = allocate_memory(20);
    strcpy(str2, "World");

    printf("%s %s\n", str1, str2);

    free_memory(str1);
    free_memory(str2);

    return 0;
}