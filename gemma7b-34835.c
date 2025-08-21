//Gemma-7B DATASET v1.0 Category: Memory management ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_MEMORY_SIZE 1024

typedef struct MemoryBlock {
    struct MemoryBlock* next;
    void* data;
    int size;
} MemoryBlock;

MemoryBlock* head = NULL;

void* allocateMemory(int size) {
    MemoryBlock* newBlock = malloc(sizeof(MemoryBlock) + size);
    newBlock->next = head;
    head = newBlock;
    newBlock->size = size;
    newBlock->data = (void*) ((char*) newBlock + sizeof(MemoryBlock));
    return newBlock->data;
}

void freeMemory(void* ptr) {
    MemoryBlock* current = head;
    MemoryBlock* previous = NULL;

    while (current) {
        if (current->data == ptr) {
            if (previous) {
                previous->next = current->next;
            } else {
                head = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }

    return NULL;
}

int main() {
    allocateMemory(10);
    allocateMemory(20);
    allocateMemory(30);
    allocateMemory(40);

    freeMemory(allocateMemory(50));

    return 0;
}