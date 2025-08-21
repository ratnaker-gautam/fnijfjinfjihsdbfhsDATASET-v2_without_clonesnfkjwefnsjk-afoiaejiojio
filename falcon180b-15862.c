//Falcon-180B DATASET v1.0 Category: Memory management ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    void *ptr;
    size_t size;
    char *filename;
    int line;
} MemoryBlock;

static MemoryBlock *blocks = NULL;
static size_t num_blocks = 0;

void init_mem_manager() {
    blocks = malloc(sizeof(MemoryBlock) * MAX_SIZE);
    if (blocks == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }
    memset(blocks, 0, sizeof(MemoryBlock) * MAX_SIZE);
    num_blocks = 0;
}

void *my_malloc(size_t size, const char *filename, int line) {
    if (num_blocks >= MAX_SIZE) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }
    MemoryBlock *block = &blocks[num_blocks++];
    block->ptr = malloc(size);
    block->size = size;
    block->filename = strdup(filename);
    block->line = line;
    return block->ptr;
}

void my_free(void *ptr) {
    for (int i = 0; i < num_blocks; i++) {
        if (blocks[i].ptr == ptr) {
            free(blocks[i].ptr);
            free(blocks[i].filename);
            num_blocks--;
            return;
        }
    }
    fprintf(stderr, "Invalid pointer\n");
    exit(1);
}

void print_mem_usage() {
    printf("Total memory allocated: %zu bytes\n", num_blocks * MAX_SIZE);
}

int main() {
    init_mem_manager();
    void *ptr1 = my_malloc(100, __FILE__, __LINE__);
    void *ptr2 = my_malloc(200, __FILE__, __LINE__);
    void *ptr3 = my_malloc(300, __FILE__, __LINE__);
    printf("Allocated %zu bytes at %s:%d\n", 100, __FILE__, __LINE__);
    printf("Allocated %zu bytes at %s:%d\n", 200, __FILE__, __LINE__);
    printf("Allocated %zu bytes at %s:%d\n", 300, __FILE__, __LINE__);
    my_free(ptr1);
    my_free(ptr2);
    my_free(ptr3);
    print_mem_usage();
    return 0;
}