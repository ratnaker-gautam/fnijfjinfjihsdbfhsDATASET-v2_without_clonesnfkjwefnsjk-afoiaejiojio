//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_BLOCKS 100
#define BLOCK_SIZE 1024

typedef struct {
    size_t size;
    bool is_free;
} block_t;

block_t heap[MAX_BLOCKS];

void init() {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        heap[i].size = BLOCK_SIZE;
        heap[i].is_free = true;
    }
}

void* malloc(size_t num_bytes) {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (heap[i].size >= num_bytes && heap[i].is_free) {
            heap[i].is_free = false;
            return (void*)&heap[i];
        }
    }
    return NULL;
}

void free(void* ptr) {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if ((void*)&heap[i] == ptr) {
            heap[i].is_free = true;
            break;
        }
    }
}

int main() {
    init();
    void* ptr1 = malloc(1024);
    void* ptr2 = malloc(512);
    void* ptr3 = malloc(2048);
    printf("Allocated 3 blocks of memory.\n");
    free(ptr1);
    printf("Freed first block.\n");
    void* ptr4 = malloc(4096);
    printf("Allocated fourth block.\n");
    free(ptr2);
    printf("Freed second block.\n");
    free(ptr3);
    printf("Freed third block.\n");
    free(ptr4);
    printf("Freed fourth block.\n");
    return 0;
}