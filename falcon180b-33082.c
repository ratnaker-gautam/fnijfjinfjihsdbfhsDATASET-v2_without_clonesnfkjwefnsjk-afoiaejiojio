//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    void* data;
    size_t size;
    bool is_allocated;
} block_t;

block_t heap[MAX_SIZE];
int next_block = 0;

void init() {
    for (int i = 0; i < MAX_SIZE; i++) {
        heap[i].is_allocated = false;
    }
}

void* my_malloc(size_t size) {
    if (next_block >= MAX_SIZE) {
        printf("Out of memory!\n");
        return NULL;
    }

    block_t* current_block = &heap[next_block];
    current_block->size = size;
    current_block->is_allocated = true;

    void* result = (void*)((char*)current_block + sizeof(block_t));
    next_block++;

    return result;
}

void my_free(void* ptr) {
    if (ptr == NULL) {
        return;
    }

    block_t* block = (block_t*)((char*)ptr - sizeof(block_t));

    if (block->is_allocated == false) {
        printf("Invalid free!\n");
        return;
    }

    block->is_allocated = false;
}

int main() {
    init();

    void* ptr1 = my_malloc(10);
    void* ptr2 = my_malloc(20);
    void* ptr3 = my_malloc(30);

    printf("Allocated %d blocks of memory\n", next_block);

    my_free(ptr1);
    my_free(ptr2);
    my_free(ptr3);

    printf("Freed %d blocks of memory\n", next_block);

    return 0;
}