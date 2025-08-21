//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MEMORY_POOL_SIZE 1024
#define BUFFER_SIZE 100

typedef struct {
    char *data;
    size_t size;
} memory_block;

typedef struct {
    memory_block *blocks;
    size_t num_blocks;
    size_t cur_block;
} memory_pool;

memory_pool *create_memory_pool(size_t size) {
    memory_pool *pool = (memory_pool *)calloc(1, sizeof(memory_pool));
    pool->blocks = (memory_block *)calloc(size, sizeof(memory_block));
    pool->num_blocks = size;
    pool->cur_block = 0;
    return pool;
}

void destroy_memory_pool(memory_pool *pool) {
    for (size_t i = 0; i < pool->num_blocks; i++) {
        free(pool->blocks[i].data);
    }
    free(pool->blocks);
    free(pool);
}

void *allocate_memory(memory_pool *pool, size_t size) {
    if (pool->cur_block + size > pool->num_blocks) {
        size_t new_size = pool->num_blocks * 2;
        memory_block *new_blocks = (memory_block *)realloc(pool->blocks, new_size * sizeof(memory_block));
        for (size_t i = pool->num_blocks; i < new_size; i++) {
            new_blocks[i].data = (char *)calloc(1, size);
        }
        pool->blocks = new_blocks;
        pool->num_blocks = new_size;
    }
    void *ptr = pool->blocks[pool->cur_block].data;
    pool->cur_block += size;
    return ptr;
}

void deallocate_memory(memory_pool *pool, void *ptr) {
    if (ptr == NULL) {
        return;
    }
    size_t index = (size_t)ptr - (size_t)pool->blocks[0].data;
    if (index >= pool->cur_block) {
        pool->cur_block -= index;
    }
    pool->blocks[index].data = NULL;
}

int main() {
    srand(time(NULL));
    memory_pool *pool = create_memory_pool(MEMORY_POOL_SIZE);
    for (size_t i = 0; i < 10; i++) {
        void *ptr = allocate_memory(pool, rand() % BUFFER_SIZE + 1);
        printf("%p\n", ptr);
        deallocate_memory(pool, ptr);
    }
    destroy_memory_pool(pool);
    return 0;
}