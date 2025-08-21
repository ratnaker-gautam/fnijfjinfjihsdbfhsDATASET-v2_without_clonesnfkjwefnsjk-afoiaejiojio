//Falcon-180B DATASET v1.0 Category: Memory management ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 10000 // Size of the heap

typedef struct block {
    size_t size; // Size of the block
    int free; // Flag indicating whether this block is available or not
    struct block *next; // Pointer to the next block
} Block;

Block *freeList = (void*)0; // Initialize free list to NULL

// Function to initialize the heap
void init() {
    freeList = (Block*)malloc(HEAP_SIZE);
    if (freeList == NULL) {
        printf("Memory error\n");
        exit(0);
    }
    freeList->size = HEAP_SIZE - sizeof(Block);
    freeList->free = 1;
    freeList->next = NULL;
}

// Function to allocate a block of memory
void *myMalloc(size_t numBytes) {
    Block *current, *prev;
    void *result;
    
    if (freeList == NULL)
        init();

    current = freeList;
    while ((((current->size) < numBytes) || ((current->free) == 0)) && (current->next!= NULL))
        current = current->next;

    if (current->size == numBytes) {
        current->free = 0;
        result = (void*)(++current);
        return result;
    } else if (current->size > numBytes + sizeof(Block)) {
        Block *newBlock = (void*)((void*)current + numBytes + sizeof(Block));
        newBlock->size = current->size - numBytes - sizeof(Block);
        newBlock->free = 1;
        newBlock->next = current->next;
        current->size = numBytes;
        current->free = 0;
        current->next = newBlock;
        result = (void*)(++current);
        return result;
    }
    return NULL;
}

// Function to free a block of memory
void myFree(void* ptr) {
    if (ptr == NULL)
        return;

    Block* blk = (Block*)ptr;
    --blk;
    blk->free = 1;
}

int main() {
    void* ptr1 = myMalloc(10);
    void* ptr2 = myMalloc(20);
    void* ptr3 = myMalloc(30);

    printf("Allocated memory: %p, %p, %p\n", ptr1, ptr2, ptr3);

    myFree(ptr1);
    myFree(ptr2);
    myFree(ptr3);

    printf("Freed memory: %p, %p, %p\n", ptr1, ptr2, ptr3);

    return 0;
}