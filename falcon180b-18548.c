//Falcon-180B DATASET v1.0 Category: Memory management ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEAP_SIZE 1000

typedef struct block {
    size_t size;
    int free;
    struct block *next;
} Block;

Block *freeList = (void*)0;
char heap[HEAP_SIZE];

void init() {
    freeList = (Block*)heap;
    freeList->size = HEAP_SIZE - sizeof(Block);
    freeList->free = 1;
    freeList->next = (void*)0;
}

void *malloc(size_t numBytes) {
    Block *current, *prev;
    void *result;

    if (freeList == NULL) {
        printf("Out of memory!\n");
        exit(1);
    }

    current = freeList;

    while ((((current->size) < numBytes) || ((current->free) == 0)) && (current->next!= NULL)) {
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

void free(void* ptr) {
    if (ptr == NULL) {
        return;
    }

    Block* blk = (Block*)ptr;
    --blk;

    blk->free = 1;
}

int main() {
    init();

    char* str1 = (char*)malloc(10);
    char* str2 = (char*)malloc(20);
    char* str3 = (char*)malloc(30);

    strcpy(str1, "Hello");
    strcpy(str2, "World");
    strcpy(str3, "How are you?");

    printf("%s\n", str1);
    printf("%s\n", str2);
    printf("%s\n", str3);

    free(str1);
    free(str2);
    free(str3);

    return 0;
}