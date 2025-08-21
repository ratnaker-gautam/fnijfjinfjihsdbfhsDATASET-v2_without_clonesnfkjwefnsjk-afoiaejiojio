//Falcon-180B DATASET v1.0 Category: Memory management ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Define the maximum size of the memory block
#define MAX_SIZE 100

// Define the structure for each memory block
typedef struct {
    int size;
    int isAllocated;
    char *data;
} MemoryBlock;

// Define the global array of memory blocks
MemoryBlock memoryBlocks[MAX_SIZE];

// Initialize the memory blocks
void initMemoryBlocks() {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        memoryBlocks[i].size = 0;
        memoryBlocks[i].isAllocated = 0;
        memoryBlocks[i].data = NULL;
    }
}

// Find the first free memory block of a given size
int findFreeMemoryBlock(int size) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (!memoryBlocks[i].isAllocated && memoryBlocks[i].size >= size) {
            return i;
        }
    }
    return -1;
}

// Allocate a memory block of a given size
void allocateMemoryBlock(int size) {
    int index = findFreeMemoryBlock(size);
    if (index!= -1) {
        memoryBlocks[index].isAllocated = 1;
        memoryBlocks[index].size = size;
        memoryBlocks[index].data = malloc(size);
    } else {
        printf("Error: Unable to allocate memory block of size %d\n", size);
    }
}

// Deallocate a memory block with a given index
void deallocateMemoryBlock(int index) {
    if (index < 0 || index >= MAX_SIZE) {
        printf("Error: Invalid memory block index\n");
        return;
    }
    if (memoryBlocks[index].isAllocated) {
        free(memoryBlocks[index].data);
        memoryBlocks[index].isAllocated = 0;
    } else {
        printf("Error: Memory block at index %d is not allocated\n", index);
    }
}

// Print the current state of the memory blocks
void printMemoryBlocks() {
    int i;
    printf("Memory blocks:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        if (memoryBlocks[i].isAllocated) {
            printf("Block %d: Size %d, Allocated\n", i, memoryBlocks[i].size);
        } else {
            printf("Block %d: Size %d, Free\n", i, memoryBlocks[i].size);
        }
    }
}

// Main function
int main() {
    initMemoryBlocks();
    allocateMemoryBlock(10);
    allocateMemoryBlock(20);
    allocateMemoryBlock(30);
    printMemoryBlocks();
    deallocateMemoryBlock(1);
    printMemoryBlocks();
    allocateMemoryBlock(40);
    printMemoryBlocks();
    deallocateMemoryBlock(0);
    deallocateMemoryBlock(2);
    printMemoryBlocks();
    return 0;
}