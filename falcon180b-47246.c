//Falcon-180B DATASET v1.0 Category: Memory management ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000

typedef struct block {
    size_t size;
    int free;
    struct block* next;
} block_t;

block_t* freeList = (void*)0;
char heap[HEAP_SIZE];

void init() {
    freeList = (block_t*)heap;
    freeList->size = HEAP_SIZE - sizeof(block_t);
    freeList->free = 1;
    freeList->next = (void*)0;
}

void* malloc(size_t numBytes) {
    block_t* current = freeList;
    while ((current->size < numBytes) && (current->next!= NULL))
        current = current->next;

    if (current->size == numBytes) {
        current->free = 0;
        return (void*)(++current);
    } else if (current->size > numBytes + sizeof(block_t)) {
        block_t* newBlock = (void*)((void*)current + numBytes + sizeof(block_t));
        newBlock->size = current->size - numBytes - sizeof(block_t);
        newBlock->free = 1;
        newBlock->next = current->next;
        current->size = numBytes;
        current->free = 0;
        current->next = newBlock;
        return (void*)(++current);
    }
    return NULL;
}

void free(void* ptr) {
    if (ptr < heap || ptr >= (heap + HEAP_SIZE))
        return;

    block_t* blk = (block_t*)ptr;
    --blk;
    blk->free = 1;
}

int main() {
    init();

    int* p1 = (int*)malloc(sizeof(int));
    *p1 = 42;

    int* p2 = (int*)malloc(sizeof(int));
    *p2 = 43;

    int* p3 = (int*)malloc(sizeof(int));
    *p3 = 44;

    printf("*p1 = %d\n", *p1);
    printf("*p2 = %d\n", *p2);
    printf("*p3 = %d\n", *p3);

    free(p1);
    free(p2);
    free(p3);

    return 0;
}