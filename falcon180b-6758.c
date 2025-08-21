//Falcon-180B DATASET v1.0 Category: Memory management ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    void* data;
    size_t size;
    bool is_allocated;
} block_t;

block_t* free_list = (void*)0;

void init() {
    free_list = (block_t*)malloc(sizeof(block_t));
    free_list->data = (void*)0;
    free_list->size = 0;
    free_list->is_allocated = false;
}

void* malloc(size_t size) {
    block_t* current = free_list;
    while (current!= (void*)0 && current->size < size) {
        current = (block_t*)current->data;
    }
    if (current == (void*)0 || current->size == 0) {
        printf("Out of memory!\n");
        exit(1);
    }
    block_t* new_block = (block_t*)current->data;
    new_block->size = size;
    new_block->is_allocated = true;
    current->size -= size + sizeof(block_t);
    current->data = (void*)(new_block + 1);
    return (void*)(new_block + 1);
}

void free(void* ptr) {
    if (ptr == (void*)0) {
        return;
    }
    block_t* block = (block_t*)ptr - 1;
    block_t* current = free_list;
    while (current!= (void*)0 && current->data!= block) {
        current = (block_t*)current->data;
    }
    if (current == (void*)0) {
        printf("Invalid free!\n");
        exit(1);
    }
    current->is_allocated = false;
    current->size += block->size + sizeof(block_t);
    current->data = block;
}

int main() {
    init();
    void* p1 = malloc(10);
    void* p2 = malloc(20);
    void* p3 = malloc(30);
    free(p1);
    free(p3);
    free(p2);
    return 0;
}