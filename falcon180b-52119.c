//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define HEAP_SIZE (1024 * 1024) // 1MB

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

void *malloc(size_t size) {
    Block *current = freeList;
    while (current->size < size) {
        current = current->next;
        if (current == (void*)0) {
            printf("Out of memory!\n");
            exit(1);
        }
    }
    if (current->size == size) {
        current->free = 0;
        return (void*)(++current);
    } else {
        Block *newBlock = (void*)((void*)current + sizeof(Block) + size);
        newBlock->size = current->size - size - sizeof(Block);
        newBlock->free = 1;
        newBlock->next = current->next;
        current->size = size;
        current->free = 0;
        return (void*)(++current);
    }
}

void free(void* ptr) {
    if (ptr == (void*)0 || ptr >= heap + HEAP_SIZE) {
        printf("Invalid pointer!\n");
        exit(1);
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
    sprintf(str1, "Hello");
    sprintf(str2, "World");
    sprintf(str3, "This is a test!");
    printf("%s %s %s\n", str1, str2, str3);
    free(str1);
    free(str2);
    free(str3);
    return 0;
}