//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Memory pool definition
struct mempool {
    void *base_addr;
    size_t size;
    void *free_list;
};

// Initialize memory pool
void mempool_init(struct mempool *pool, void *base_addr, size_t size) {
    pool->base_addr = base_addr;
    pool->size = size;
    pool->free_list = base_addr;
}

// Allocate memory from pool
void *mempool_alloc(struct mempool *pool, size_t size) {
    if (size > pool->size) {
        return NULL;
    }

    void *ptr = pool->free_list;
    pool->free_list = (void*)((char*)pool->free_list + size);
    return ptr;
}

// Free memory to pool
void mempool_free(struct mempool *pool, void *ptr) {
    // Check if pointer is within memory pool
    if (ptr < pool->base_addr || ptr >= (void*)((char*)pool->base_addr + pool->size)) {
        return;
    }

    // Insert pointer into free list
    *(void**)ptr = pool->free_list;
    pool->free_list = ptr;
}

// Example usage
int main() {
    // Create a memory pool
    char buffer[1024];
    struct mempool pool;
    mempool_init(&pool, buffer, sizeof(buffer));

    // Allocate and free memory from pool
    char *str1 = (char*)mempool_alloc(&pool, 100);
    char *str2 = (char*)mempool_alloc(&pool, 200);
    mempool_free(&pool, str1);
    char *str3 = (char*)mempool_alloc(&pool, 300);

    // Use allocated memory
    printf("str1: %s\n", str2);
    printf("str2: %s\n", str3);

    return 0;
}