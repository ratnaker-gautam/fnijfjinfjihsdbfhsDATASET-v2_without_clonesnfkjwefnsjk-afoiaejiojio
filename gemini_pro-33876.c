//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// A custom memory allocator that allocates memory in chunks of a fixed size.
typedef struct Chunk {
    void* start;
    size_t size;
    struct Chunk* next;
} Chunk;

// The memory pool managed by the custom allocator.
typedef struct MemoryPool {
    Chunk* first;
    size_t chunk_size;
    size_t free_memory;
} MemoryPool;

// Initialize the memory pool with the specified chunk size.
void memory_pool_init(MemoryPool* pool, size_t chunk_size) {
    pool->first = NULL;
    pool->chunk_size = chunk_size;
    pool->free_memory = 0;
}

// Allocate a block of memory from the pool.
void* memory_pool_alloc(MemoryPool* pool, size_t size) {
    // Check if there is enough free memory in the pool.
    if (size > pool->free_memory) {
        // Allocate a new chunk.
        Chunk* chunk = malloc(sizeof(Chunk) + pool->chunk_size);
        if (chunk == NULL) {
            return NULL;
        }
        chunk->start = (void*)(chunk + 1);
        chunk->size = pool->chunk_size;
        chunk->next = pool->first;
        pool->first = chunk;
        pool->free_memory += pool->chunk_size;
    }

    // Find a block of memory in the pool that is large enough to hold the requested size.
    Chunk* curr = pool->first;
    while (curr != NULL) {
        if (curr->size >= size) {
            // Allocate the block of memory from the chunk.
            void* ptr = curr->start;
            curr->start = (void*)((char*)curr->start + size);
            curr->size -= size;
            pool->free_memory -= size;
            return ptr;
        }
        curr = curr->next;
    }

    // No block of memory in the pool is large enough to hold the requested size.
    return NULL;
}

// Free a block of memory back to the pool.
void memory_pool_free(MemoryPool* pool, void* ptr) {
    // Find the chunk that contains the block of memory.
    Chunk* curr = pool->first;
    while (curr != NULL) {
        if (curr->start <= ptr && ptr < (void*)((char*)curr->start + curr->size)) {
            // Free the block of memory from the chunk.
            curr->size += (void*)((char*)ptr - (char*)curr->start);
            curr->start = ptr;
            pool->free_memory += (void*)((char*)ptr - (char*)curr->start);
            return;
        }
        curr = curr->next;
    }
}

// Destroy the memory pool and free all allocated chunks.
void memory_pool_destroy(MemoryPool* pool) {
    Chunk* curr = pool->first;
    while (curr != NULL) {
        Chunk* next = curr->next;
        free(curr);
        curr = next;
    }
}

// Example usage of the custom memory allocator.
int main() {
    // Initialize the memory pool with a chunk size of 1024 bytes.
    MemoryPool pool;
    memory_pool_init(&pool, 1024);

    // Allocate several blocks of memory from the pool.
    void* ptr1 = memory_pool_alloc(&pool, 512);
    void* ptr2 = memory_pool_alloc(&pool, 256);
    void* ptr3 = memory_pool_alloc(&pool, 128);

    // Use the allocated memory.

    // Free the blocks of memory back to the pool.
    memory_pool_free(&pool, ptr1);
    memory_pool_free(&pool, ptr2);
    memory_pool_free(&pool, ptr3);

    // Destroy the memory pool.
    memory_pool_destroy(&pool);

    return 0;
}