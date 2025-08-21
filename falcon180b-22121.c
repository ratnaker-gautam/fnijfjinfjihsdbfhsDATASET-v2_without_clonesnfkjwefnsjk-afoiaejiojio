//Falcon-180B DATASET v1.0 Category: Memory management ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define HEAP_SIZE 100000

typedef struct block_t {
    size_t size;
    bool free;
    struct block_t *next;
} Block;

Block *freeList = (void*)0;
char heap[HEAP_SIZE];

void init() {
    freeList = (Block*)heap;
    freeList->size = HEAP_SIZE - sizeof(Block);
    freeList->free = true;
    freeList->next = (void*)0;
}

void *myMalloc(size_t numBytes) {
    Block *current, *prev;
    void *result;
    
    if (freeList == NULL) {
        printf("Out of memory!\n");
        exit(1);
    }
    
    current = freeList;
    while ((((current->size) < numBytes) || ((current->free) == false)) && (current->next!= NULL)) {
        prev = current;
        current = current->next;
    }

    if (current->size == numBytes) {
        current->free = false;
        result = (void*)(++current);
        return result;
    } else if (current->size > numBytes + sizeof(Block)) {
        Block *newBlock = (void*)((void*)current + numBytes + sizeof(Block));
        newBlock->size = current->size - numBytes - sizeof(Block);
        newBlock->free = true;
        newBlock->next = current->next;
        current->size = numBytes;
        current->free = false;
        current->next = newBlock;
        result = (void*)(++current);
        return result;
    }
    return NULL;
}

void myFree(void* ptr) {
    if (ptr < heap || ptr >= heap + HEAP_SIZE) {
        printf("Invalid pointer!\n");
        return;
    }
    
    Block* blk = (Block*)ptr;
    --blk;
    blk->free = true;
}

int main() {
    init();

    void* ptr1 = myMalloc(20);
    void* ptr2 = myMalloc(30);
    void* ptr3 = myMalloc(40);

    printf("Mallocated %d bytes at %p\n", 20, ptr1);
    printf("Mallocated %d bytes at %p\n", 30, ptr2);
    printf("Mallocated %d bytes at %p\n", 40, ptr3);

    myFree(ptr1);
    myFree(ptr2);
    myFree(ptr3);

    return 0;
}