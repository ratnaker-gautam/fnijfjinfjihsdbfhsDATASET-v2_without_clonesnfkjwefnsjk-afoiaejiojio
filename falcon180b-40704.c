//Falcon-180B DATASET v1.0 Category: Memory management ; Style: accurate
#include<stdio.h>
#include<stdlib.h>

#define HEAP_SIZE 1000 // size of the heap

typedef struct block {
    size_t size; // size of the block
    int free; // flag indicating whether the block is available or not
    struct block *next; // pointer to the next block
} Block;

Block *freeList = (void*)0; // initialize free list to NULL
char heap[HEAP_SIZE]; // our heap

// Function to initialize our heap
void init() {
    freeList = (Block*)heap; // point to the start of the heap
    freeList->size = HEAP_SIZE - sizeof(Block);
    freeList->free = 1;
    freeList->next = (void*)0;
}

// Our malloc function
void *myMalloc(size_t numBytes) {
    Block *current, *prev;
    void *result;

    current = freeList;
    while ((((current->size) < numBytes) || ((current->free) == 0)) && (current!= freeList)) {
        prev = current;
        current = current->next;
    }

    if ((current->size) == numBytes) {
        current->free = 0;
        result = (void*)(++current);
        return result;
    } else if ((current->size) > (numBytes + sizeof(Block))) {
        Block *newBlock = (void*)((void*)current + numBytes + sizeof(Block));
        newBlock->size = (current->size) - numBytes - sizeof(Block);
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

// Our free function
void myFree(void* ptr) {
    if (ptr!= NULL) {
        Block* blk = (Block*)ptr;
        --blk;
        blk->free = 1;
    }
}

int main() {
    init();
    void* ptr1 = myMalloc(10);
    void* ptr2 = myMalloc(20);
    void* ptr3 = myMalloc(30);

    printf("Pointer 1: %p\n", ptr1);
    printf("Pointer 2: %p\n", ptr2);
    printf("Pointer 3: %p\n", ptr3);

    myFree(ptr1);
    myFree(ptr2);
    myFree(ptr3);

    return 0;
}