//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define our memory block structure
typedef struct {
    void* address;
    size_t size;
    bool is_allocated;
} MemoryBlock;

// Initialize our memory pool with a fixed size
#define MEMORY_POOL_SIZE 1000
static MemoryBlock memory_pool[MEMORY_POOL_SIZE];

// Initialize all blocks as unallocated
void init_memory_pool() {
    for (int i = 0; i < MEMORY_POOL_SIZE; i++) {
        memory_pool[i].address = NULL;
        memory_pool[i].size = 0;
        memory_pool[i].is_allocated = false;
    }
}

// Our custom malloc function
void* my_malloc(size_t size) {
    // Search for a free block large enough to hold the requested size
    for (int i = 0; i < MEMORY_POOL_SIZE; i++) {
        if (!memory_pool[i].is_allocated && memory_pool[i].size >= size) {
            // Found a suitable block, mark it as allocated and return its address
            memory_pool[i].is_allocated = true;
            return memory_pool[i].address;
        }
    }

    // No suitable block found, return NULL
    return NULL;
}

// Our custom free function
void my_free(void* ptr) {
    // Search for the block containing the given pointer
    for (int i = 0; i < MEMORY_POOL_SIZE; i++) {
        if (memory_pool[i].address == ptr) {
            // Found the block, mark it as unallocated
            memory_pool[i].is_allocated = false;
            break;
        }
    }
}

int main() {
    init_memory_pool();

    void* block1 = my_malloc(10);
    void* block2 = my_malloc(20);
    void* block3 = my_malloc(30);

    printf("Allocated blocks: %p %p %p\n", block1, block2, block3);

    my_free(block2);

    printf("Freeing block %p\n", block2);

    void* block4 = my_malloc(40);

    printf("Allocated block %p\n", block4);

    return 0;
}