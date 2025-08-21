//Falcon-180B DATASET v1.0 Category: Memory management ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct block {
    size_t size;
    int free;
    struct block *next;
} block_t;

block_t *free_list = (void*)0;

void init() {
    free_list = (block_t*)malloc(sizeof(block_t));
    free_list->size = MAX_SIZE - sizeof(block_t);
    free_list->free = 1;
    free_list->next = (void*)0;
}

void *my_malloc(size_t num) {
    block_t *current = free_list;
    block_t *prev = (void*)0;

    while (current!= (void*)0 && current->size < num) {
        prev = current;
        current = current->next;
    }

    if (current == (void*)0) {
        current = (block_t*)malloc(sizeof(block_t) + num);
        current->size = num;
        current->free = 0;
        current->next = (void*)0;
    } else {
        block_t *new_block = (void*)((int)current + num + sizeof(block_t));
        new_block->size = current->size - num - sizeof(block_t);
        new_block->free = 1;
        new_block->next = current->next;
        current->size = num;
        current->free = 0;
        current->next = new_block;
    }

    return (void*)(++current);
}

void my_free(void* ptr) {
    if (ptr <= (void*)free_list || ptr >= (void*)(free_list->next)) {
        printf("Invalid pointer\n");
        return;
    }

    block_t* blk = (block_t*)ptr;
    --blk;

    if (blk->next!= (void*)0) {
        blk->next->free = 1;
    }

    blk->free = 1;
}

int main() {
    init();

    void* ptr1 = my_malloc(50);
    void* ptr2 = my_malloc(100);
    void* ptr3 = my_malloc(200);

    printf("Allocated %d bytes at %p\n", 50, ptr1);
    printf("Allocated %d bytes at %p\n", 100, ptr2);
    printf("Allocated %d bytes at %p\n", 200, ptr3);

    my_free(ptr1);
    my_free(ptr2);
    my_free(ptr3);

    return 0;
}