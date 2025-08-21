//Falcon-180B DATASET v1.0 Category: Memory management ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000 // size of the heap
#define BLOCK_SIZE 16 // size of each block in the heap

typedef struct block {
    size_t size; // size of the block
    int free; // flag indicating whether this block is available or not
    struct block *next; // pointer to the next block
} Block;

Block *freeList = (void*)0; // initialize free list to NULL

// Function to initialize the heap
void init() {
    char *heap = (char*)malloc(HEAP_SIZE); // allocate memory for the heap
    if (heap == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    freeList = (Block*)heap; // set the free list to the beginning of the heap
    freeList->size = HEAP_SIZE - sizeof(Block);
    freeList->free = 1;
    freeList->next = NULL;
}

// Function to allocate a block of memory from the heap
void *myMalloc(size_t numBytes) {
    Block *current, *prev;
    void *result;

    current = freeList;
    while ((((current->size) < numBytes) || ((current->free) == 0)) && (current!= NULL)) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Out of memory\n");
        return NULL;
    }

    if (current->size == numBytes) {
        current->free = 0;
        result = (void*)(++current);
        return result;
    } else if (current->size > numBytes + sizeof(Block)) {
        Block *newBlock = (void*)((char*)current + numBytes + sizeof(Block));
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

// Function to print the current state of the heap
void printHeap() {
    Block* current = freeList;
    while (current!= NULL) {
        if (current->free == 0)
            printf("Busy ");
        else
            printf("Free ");
        printf("Block at %p of size %d\n", current, current->size);
        current = current->next;
    }
}

int main() {
    init();
    void* ptr1 = myMalloc(10);
    void* ptr2 = myMalloc(20);
    void* ptr3 = myMalloc(30);

    printf("Heap after allocating 10, 20 and 30 bytes:\n");
    printHeap();

    myFree(ptr1);
    myFree(ptr3);

    printf("\nHeap after freeing first and third blocks:\n");
    printHeap();

    return 0;
}