//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMORY 1024

typedef struct MemoryBlock {
    size_t size;
    struct MemoryBlock *next;
} MemoryBlock;

MemoryBlock *freeList = NULL;

void initMemory() {
    freeList = (MemoryBlock *)malloc(MAX_MEMORY);
    if (freeList == NULL) {
        fprintf(stderr, "Memory Initialization Failed!\n");
        exit(EXIT_FAILURE);
    }
    freeList->size = MAX_MEMORY - sizeof(MemoryBlock);
    freeList->next = NULL;
}

void *myMalloc(size_t size) {
    MemoryBlock *current = freeList;
    MemoryBlock *previous = NULL;

    while (current) {
        if (current->size >= size) {
            if (current->size > size + sizeof(MemoryBlock)) {
                MemoryBlock *newBlock = (MemoryBlock *)((char *)current + sizeof(MemoryBlock) + size);
                newBlock->size = current->size - size - sizeof(MemoryBlock);
                newBlock->next = current->next;
                current->next = newBlock;
                current->size = size;
            }

            if (previous) {
                previous->next = current->next;
            } else {
                freeList = current->next;
            }

            return (char *)current + sizeof(MemoryBlock);
        }
        previous = current;
        current = current->next;
    }
    
    return NULL; // Not enough memory
}

void myFree(void *ptr) {
    if (!ptr) return;

    MemoryBlock *block = (MemoryBlock *)((char *)ptr - sizeof(MemoryBlock));
    block->next = freeList;
    freeList = block;
}

void displayMemory() {
    MemoryBlock *current = freeList;
    printf("Free Memory Blocks:\n");
    while (current) {
        printf("Block size: %zu bytes\n", current->size);
        current = current->next;
    }
}

void memoryOverflowExample() {
    char *str1 = (char *)myMalloc(400);
    char *str2 = (char *)myMalloc(600);
    char *str3 = (char *)myMalloc(100);

    strcpy(str1, "Hello, this is a string allocated with custom malloc.");
    printf("%s\n", str1);
    
    printf("Attempting to allocate more than remaining space:\n");
    char *overflowAlloc = (char *)myMalloc(300);
    if (overflowAlloc == NULL) {
        printf("Allocation failed due to insufficient memory.\n");
    }

    myFree(str1);
    myFree(str2);
    myFree(str3);
}

int main() {
    initMemory();

    displayMemory();
    
    memoryOverflowExample();

    printf("Memory after allocations:\n");
    displayMemory();

    return 0;
}