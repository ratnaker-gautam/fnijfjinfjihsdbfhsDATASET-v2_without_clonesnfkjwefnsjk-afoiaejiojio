//Falcon-180B DATASET v1.0 Category: Memory management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 1000
#define MAX_BLOCK_SIZE 100

typedef struct block {
    size_t size;
    char data[MAX_BLOCK_SIZE];
} block_t;

typedef struct block_header {
    size_t size;
    int is_free;
} block_header_t;

block_t *heap = (void*)0;
block_header_t *free_list = (void*)0;

void init() {
    heap = (block_t*)malloc(MAX_BLOCKS * sizeof(block_t));
    if (heap == NULL) {
        printf("Error: Failed to allocate memory for heap.\n");
        exit(1);
    }
    memset(heap, 0, MAX_BLOCKS * sizeof(block_t));

    free_list = (block_header_t*)heap;
    free_list->size = MAX_BLOCKS - 1;
    free_list->is_free = 1;
}

void *my_malloc(size_t size) {
    block_header_t *current = free_list;
    while (current->size < size) {
        current = (block_header_t*)((char*)current + current->size + sizeof(block_header_t));
    }

    if (current->size == size) {
        current->is_free = 0;
        return (void*)(current + 1);
    } else {
        current->size = size;
        return (void*)(current + 1);
    }
}

void my_free(void* ptr) {
    if (ptr == NULL) {
        return;
    }

    block_header_t* header = (block_header_t*)((char*)ptr - sizeof(block_header_t));
    header->is_free = 1;

    block_header_t* prev = (block_header_t*)((char*)header - header->size - sizeof(block_header_t));
    block_header_t* next = (block_header_t*)((char*)header + header->size + sizeof(block_header_t));

    if (prev->size + prev->is_free == 0) {
        prev->size = header->size + header->is_free;
    } else if (next->size + next->is_free == 0) {
        next->size = header->size + header->is_free;
    }
}

int main() {
    init();

    char* str1 = (char*)my_malloc(10);
    strcpy(str1, "Hello");

    char* str2 = (char*)my_malloc(20);
    strcpy(str2, "World");

    printf("Strings: %s %s\n", str1, str2);

    my_free(str1);
    my_free(str2);

    return 0;
}