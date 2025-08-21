//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAP_SIZE (1024 * 1024)
#define BUFFER_SIZE (64 * 1024)

struct memory_block {
    void *addr;
    size_t size;
    struct memory_block *next;
};

struct memory_block *memory_blocks = NULL;

void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t offset) {
    if (len > MAP_SIZE) {
        len = MAP_SIZE;
    }
    void *ret = mmap(addr, len, prot, flags, fd, offset);
    if (ret == MAP_FAILED) {
        return ret;
    }
    struct memory_block *block = malloc(sizeof(struct memory_block));
    block->addr = ret;
    block->size = len;
    block->next = memory_blocks;
    memory_blocks = block;
    return ret;
}

void *malloc_aligned(size_t size, size_t alignment) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        return NULL;
    }
    size_t align = alignment - (size_t)ptr % alignment;
    if (align > 0) {
        ptr = realloc(ptr, size + align);
        if (ptr == NULL) {
            free(ptr);
            return NULL;
        }
    }
    return ptr;
}

void *malloc_zero(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        return NULL;
    }
    memset(ptr, 0, size);
    return ptr;
}

void print_memory_usage(void) {
    struct memory_block *block = memory_blocks;
    while (block != NULL) {
        printf("Block %p, size %zu\n", block->addr, block->size);
        block = block->next;
    }
}

int main(void) {
    // Create a large memory block
    void *block = mmap(NULL, BUFFER_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (block == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    // Allocate a smaller block inside the large block
    void *sub_block = malloc_aligned(32, 4);
    if (sub_block == NULL) {
        perror("malloc_aligned");
        return 1;
    }

    // Allocate another smaller block inside the large block
    void *sub_block2 = malloc_aligned(16, 4);
    if (sub_block2 == NULL) {
        perror("malloc_aligned");
        return 1;
    }

    // Print the memory usage
    print_memory_usage();

    // Free the smaller blocks
    free(sub_block);
    free(sub_block2);

    // Unmap the large block
    munmap(block, BUFFER_SIZE);

    return 0;
}