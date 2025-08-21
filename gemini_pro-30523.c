//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: irregular
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

#define MAX_MEMORY 1024 // In MB

typedef struct memory_block {
    size_t size;
    void *addr;
} memory_block;

static memory_block *blocks = NULL;
static size_t num_blocks = 0;
static size_t total_memory = 0;

void *alloc(size_t size) {
    if (total_memory + size > MAX_MEMORY) {
        return NULL;
    }

    void *addr = malloc(size);
    if (addr == NULL) {
        return NULL;
    }

    memory_block block = {size, addr};
    blocks = realloc(blocks, (num_blocks + 1) * sizeof(memory_block));
    blocks[num_blocks] = block;
    num_blocks++;
    total_memory += size;

    return addr;
}

void free(void *addr) {
    for (size_t i = 0; i < num_blocks; i++) {
        if (blocks[i].addr == addr) {
            total_memory -= blocks[i].size;

            for (size_t j = i; j < num_blocks - 1; j++) {
                blocks[j] = blocks[j + 1];
            }

            num_blocks--;
            return;
        }
    }
}

size_t get_total_memory() {
    return total_memory >> 20; // Convert to MB
}

void print_memory_usage() {
    printf("Total memory usage: %lu MB\n", get_total_memory());

    for (size_t i = 0; i < num_blocks; i++) {
        printf("Block %lu: size = %lu MB, addr = %p\n", i, blocks[i].size >> 20, blocks[i].addr);
    }
}

int main() {
    void *block1 = alloc(50 * 1024 * 1024); // 50 MB
    void *block2 = alloc(100 * 1024 * 1024); // 100 MB
    void *block3 = alloc(150 * 1024 * 1024); // 150 MB

    print_memory_usage();

    free(block1);
    free(block2);

    print_memory_usage();

    return 0;
}