//Falcon-180B DATASET v1.0 Category: Memory management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Struct to hold the block information
typedef struct block {
    size_t size; // Size of the block
    int free; // Flag to indicate if the block is free or not
    struct block* next; // Pointer to the next block
} Block;

// Global variables
Block* freeList = NULL; // Pointer to the first free block
Block* heap = NULL; // Pointer to the start of the heap

// Function to initialize the memory manager
void init() {
    Block* newBlock = (void*)malloc(4096); // Allocate a new block of memory
    if(newBlock == NULL) {
        printf("Error: Failed to allocate memory for the heap.\n");
        exit(1);
    }
    heap = newBlock; // Set the heap pointer to the start of the new block
    freeList = heap; // Set the free list pointer to the start of the heap
    freeList->size = 4096 - sizeof(Block);
    freeList->free = true;
    freeList->next = NULL;
}

// Function to allocate a block of memory
void* malloc(size_t size) {
    Block* current = freeList;
    while(current!= NULL && current->size < size) {
        current = current->next;
    }
    if(current == NULL) {
        printf("Error: Out of memory.\n");
        return NULL;
    }
    if(current->size == size) {
        current->free = false;
        return (void*)((int)current + sizeof(Block));
    } else {
        Block* newBlock = (void*)malloc(4096); // Allocate a new block of memory
        if(newBlock == NULL) {
            printf("Error: Failed to allocate memory for the heap.\n");
            exit(1);
        }
        Block* remainder = (void*)((int)newBlock + sizeof(Block) + size);
        remainder->size = 4096 - sizeof(Block) - size;
        remainder->free = true;
        remainder->next = current->next;
        current->next = remainder;
        current->size = size;
        current->free = false;
        return (void*)((int)current + sizeof(Block));
    }
}

// Function to free a block of memory
void free(void* ptr) {
    if(ptr == NULL) {
        return;
    }
    Block* block = (Block*)((int)ptr - sizeof(Block));
    block->free = true;
}

// Function to print the current state of the memory manager
void printState() {
    printf("Memory Manager State:\n");
    printf("---------------------\n");
    Block* current = freeList;
    while(current!= NULL) {
        printf("Block at %p, size %zu, free %s\n", current, current->size, current->free? "true" : "false");
        current = current->next;
    }
}

int main() {
    init();
    void* ptr1 = malloc(1024);
    void* ptr2 = malloc(2048);
    void* ptr3 = malloc(4096);
    printState();
    free(ptr1);
    free(ptr3);
    printState();
    return 0;
}