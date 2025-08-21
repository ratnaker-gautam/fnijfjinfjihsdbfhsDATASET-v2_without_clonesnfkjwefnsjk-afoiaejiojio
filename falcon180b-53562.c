//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_MEMORY_BLOCKS 100
#define MAX_BLOCK_SIZE 1000

typedef struct {
    char name[32];
    size_t size;
    bool in_use;
} MemoryBlock;

MemoryBlock memory_blocks[MAX_MEMORY_BLOCKS];
size_t num_memory_blocks = 0;

void initialize_memory_monitor() {
    for (int i = 0; i < MAX_MEMORY_BLOCKS; i++) {
        memory_blocks[i].in_use = false;
    }
}

void* allocate_memory(size_t size, const char* name) {
    if (num_memory_blocks >= MAX_MEMORY_BLOCKS) {
        printf("Error: out of memory\n");
        return NULL;
    }

    MemoryBlock* block = &memory_blocks[num_memory_blocks];
    strncpy(block->name, name, 32);
    block->size = size;
    block->in_use = true;
    num_memory_blocks++;

    return (void*)block;
}

void free_memory(void* ptr) {
    MemoryBlock* block = (MemoryBlock*)ptr;
    block->in_use = false;
}

void print_memory_usage() {
    printf("Memory usage:\n");
    for (int i = 0; i < num_memory_blocks; i++) {
        if (memory_blocks[i].in_use) {
            printf("%s %zu bytes\n", memory_blocks[i].name, memory_blocks[i].size);
        }
    }
}

int main() {
    initialize_memory_monitor();

    void* ptr1 = allocate_memory(100, "ptr1");
    void* ptr2 = allocate_memory(200, "ptr2");
    void* ptr3 = allocate_memory(300, "ptr3");

    print_memory_usage();

    free_memory(ptr1);

    print_memory_usage();

    free_memory(ptr2);
    free_memory(ptr3);

    print_memory_usage();

    return 0;
}