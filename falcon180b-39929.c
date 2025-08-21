//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

/* A structure to hold the metadata for each block of memory */
typedef struct {
    size_t size; /* The size of the block */
    int free; /* Whether the block is available or not */
} block_t;

/* The total amount of memory available */
#define MEMORY_SIZE 1000000

/* The first block of memory */
static block_t memory[MEMORY_SIZE];

/* Initialize the memory manager */
void init_memory() {
    int i;
    for (i = 0; i < MEMORY_SIZE; i++) {
        memory[i].size = 0;
        memory[i].free = 1;
    }
}

/* Allocate a block of memory */
void *my_malloc(size_t size) {
    int i;
    for (i = 0; i < MEMORY_SIZE; i++) {
        if (memory[i].size == size && memory[i].free) {
            memory[i].free = 0;
            return (void *)&memory[i + 1];
        }
    }
    return NULL;
}

/* Free a block of memory */
void my_free(void *ptr) {
    if (ptr == NULL)
        return;
    int i = ((block_t *)ptr) - memory;
    memory[i].free = 1;
}

/* Print the current state of the memory manager */
void print_memory() {
    int i;
    for (i = 0; i < MEMORY_SIZE; i++) {
        if (memory[i].size!= 0) {
            printf("Block %d: Size %zu, Free %s\n", i, memory[i].size,
                   memory[i].free? "Yes" : "No");
        }
    }
}

int main() {
    init_memory();
    void *ptr1 = my_malloc(100);
    void *ptr2 = my_malloc(200);
    void *ptr3 = my_malloc(300);
    print_memory();
    my_free(ptr1);
    my_free(ptr2);
    print_memory();
    return 0;
}