//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEM_POOL_SIZE 1024

struct mem_pool {
    void *base;
    size_t size;
    struct mem_pool *next;
};

struct mem_block {
    void *data;
    size_t size;
    struct mem_block *next;
};

void *malloc(size_t size) {
    struct mem_pool *pool = (struct mem_pool *)malloc(MEM_POOL_SIZE);
    if (!pool) {
        return NULL;
    }

    pool->size = size;
    pool->next = NULL;

    if (size > MEM_POOL_SIZE) {
        struct mem_block *block = (struct mem_block *)malloc(size);
        if (!block) {
            return NULL;
        }

        block->data = pool->base;
        block->size = size;
        pool->base = block->data;
        pool->next = block;
    } else {
        pool->base = (void *)pool;
    }

    return pool->base;
}

void free(void *ptr) {
    struct mem_pool *pool = (struct mem_pool *)ptr;
    if (!pool) {
        return;
    }

    if (pool->next) {
        pool->next->base = pool->base;
        pool->next->size = pool->size;
    } else {
        free(pool->base);
    }

    free(pool);
}

int main() {
    void *ptr = malloc(100);
    if (!ptr) {
        printf("Failed to allocate memory\n");
        return 1;
    }

    printf("Allocated memory at %p\n", ptr);

    free(ptr);

    return 0;
}