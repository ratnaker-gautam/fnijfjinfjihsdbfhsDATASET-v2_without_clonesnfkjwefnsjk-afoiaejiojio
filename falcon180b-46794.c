//Falcon-180B DATASET v1.0 Category: Memory management ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000 // Size of the heap

typedef struct block {
    size_t size; // Size of the block
    int free; // Flag indicating whether this block is available or not
    struct block *next; // Pointer to the next block
} Block;

Block *freeList = (void*)0; // Initialize free list to NULL
char heap[HEAP_SIZE]; // Our heap

// Function to initialize our heap
void init() {
    freeList = (Block*)heap; // Point to the start of the heap
    freeList->size = HEAP_SIZE - sizeof(Block);
    freeList->free = 1;
    freeList->next = (void*)0;
}

// Our futuristic malloc function
void *malloc(size_t numBytes) {
    Block *current, *prev;
    void *result;
    
    if (freeList == NULL) {
        init(); // If our freelist is empty, initialize the heap
    }
    
    current = freeList;
    while ((((current->size) < numBytes) || ((current->free) == 0)) && (current!= freeList)) {
        prev = current;
        current = current->next;
    }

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

// Our futuristic free function
void free(void* ptr) {
    if (ptr == NULL) {
        return;
    }

    Block* blk = (Block*)ptr;
    --blk;
    blk->free = 1;
}

int main() {
    void* ptr1 = malloc(10);
    void* ptr2 = malloc(20);
    void* ptr3 = malloc(30);

    printf("Pointer 1: %p\n", ptr1);
    printf("Pointer 2: %p\n", ptr2);
    printf("Pointer 3: %p\n", ptr3);

    free(ptr1);
    free(ptr2);
    free(ptr3);

    return 0;
}