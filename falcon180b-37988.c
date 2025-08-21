//Falcon-180B DATASET v1.0 Category: Memory management ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 1000000 // 1 MB heap

int heap[HEAP_SIZE]; // our heap
int freeList = 0; // index of first free block

void init() {
    for (int i = 0; i < HEAP_SIZE; i++) {
        heap[i] = -1; // mark all blocks as used
    }
    freeList = 0; // reset free list
}

int alloc(int size) {
    int blockSize = size + 8; // add 8 bytes for block header and footer
    int index = freeList;

    while (heap[index]!= -1 || heap[index + blockSize - 1]!= -1) {
        index = (index + 1) % HEAP_SIZE;
    }

    heap[index] = blockSize;
    heap[index + blockSize - 1] = blockSize;

    freeList = (freeList + blockSize + 7) % HEAP_SIZE; // move free list to next block

    return index;
}

void dealloc(int index) {
    int blockSize = heap[index];

    heap[index] = -1;
    heap[index + blockSize - 1] = -1;

    freeList = (freeList - blockSize + HEAP_SIZE) % HEAP_SIZE; // move free list back
}

int main() {
    init();

    int* p1 = (int*) alloc(16);
    *p1 = 42;

    int* p2 = (int*) alloc(32);
    *p2 = 1337;

    int* p3 = (int*) alloc(64);
    *p3 = 9001;

    printf("p1: %d\n", *p1);
    printf("p2: %d\n", *p2);
    printf("p3: %d\n", *p3);

    dealloc(p1 - heap);
    dealloc(p2 - heap);
    dealloc(p3 - heap);

    return 0;
}