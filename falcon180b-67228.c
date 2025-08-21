//Falcon-180B DATASET v1.0 Category: Memory management ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define HEAP_SIZE 1000 // size of the heap
#define BLOCK_SIZE 8 // size of each block in the heap

typedef struct {
    size_t size; // size of the block
    bool available; // flag to indicate if the block is available or not
} Block;

Block* heap = (void*)0; // initialize the heap to NULL
size_t heap_size = 0; // initialize the heap size to 0

void init() {
    heap = (Block*)malloc(HEAP_SIZE * BLOCK_SIZE);
    if (heap == NULL) {
        printf("Error: Unable to allocate memory for heap.\n");
        exit(1);
    }
    heap_size = HEAP_SIZE;
    for (int i = 0; i < HEAP_SIZE; i++) {
        heap[i].size = BLOCK_SIZE;
        heap[i].available = true;
    }
}

void* malloc(size_t num_bytes) {
    if (heap_size == 0) {
        init();
    }

    Block* current_block = heap;
    while ((current_block->size < num_bytes) || (!current_block->available)) {
        current_block++;
    }

    if (current_block->size == num_bytes) {
        current_block->available = false;
        return (void*)(current_block + 1);
    } else {
        current_block->size = num_bytes;
        current_block->available = false;
        return (void*)(current_block + 1);
    }
}

void free(void* ptr) {
    if ((void*)heap <= ptr) {
        printf("Error: Invalid pointer.\n");
        return;
    }

    Block* block = (Block*)ptr - 1;
    block->available = true;
}

int main() {
    int* num = (int*)malloc(sizeof(int));
    *num = 42;
    printf("The number is %d.\n", *num);
    free(num);
    return 0;
}