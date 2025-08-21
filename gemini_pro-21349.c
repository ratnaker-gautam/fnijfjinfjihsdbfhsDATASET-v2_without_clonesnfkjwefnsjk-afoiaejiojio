//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: complete
#include <stdio.h>
#include <stdlib.h>

// Create a custom memory allocator
void *my_malloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        // Handle memory allocation failure
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

// Free memory allocated with my_malloc
void my_free(void *ptr) {
    free(ptr);
}

// Create a custom memory pool
typedef struct {
    void *start;
    size_t size;
    size_t free_size;
    struct memory_block *next;
} memory_pool;

// Initialize a memory pool
void memory_pool_init(memory_pool *pool, void *start, size_t size) {
    pool->start = start;
    pool->size = size;
    pool->free_size = size;
    pool->next = NULL;
}

// Allocate memory from a memory pool
void *memory_pool_alloc(memory_pool *pool, size_t size) {
    // Check if there is enough free space in the pool
    if (size > pool->free_size) {
        // Handle memory allocation failure
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    // Allocate memory from the pool
    void *ptr = pool->start + pool->size - pool->free_size;
    pool->free_size -= size;

    return ptr;
}

// Free memory allocated from a memory pool
void memory_pool_free(memory_pool *pool, void *ptr) {
    // Calculate the offset of the freed memory block from the start of the pool
    size_t offset = ptr - pool->start;

    // Update the free size of the pool
    pool->free_size += offset;
}

// Example usage of the custom memory allocator and memory pool
int main() {
    // Create a memory pool
    memory_pool pool;
    void *pool_start = my_malloc(1024);
    memory_pool_init(&pool, pool_start, 1024);

    // Allocate memory from the memory pool
    void *ptr1 = memory_pool_alloc(&pool, 512);
    void *ptr2 = memory_pool_alloc(&pool, 256);

    // Use the allocated memory
    printf("Allocated memory from the memory pool:\n");
    printf("ptr1: %p\n", ptr1);
    printf("ptr2: %p\n", ptr2);

    // Free the allocated memory
    memory_pool_free(&pool, ptr1);
    memory_pool_free(&pool, ptr2);

    // Free the memory pool
    my_free(pool_start);

    return 0;
}