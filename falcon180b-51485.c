//Falcon-180B DATASET v1.0 Category: Memory management ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEAP_SIZE 1024

typedef struct {
    void *start;
    void *end;
    void *next;
} block;

block *free_list = (void*)0;
char heap[HEAP_SIZE];

void init() {
    free_list = (block*)heap;
    free_list->start = heap;
    free_list->end = heap + HEAP_SIZE;
    free_list->next = (void*)0;
}

void *my_malloc(int size) {
    block *current = free_list;
    while (current->end - current->start < size) {
        current = current->next;
        if (current == (void*)0) {
            printf("Out of memory!\n");
            exit(1);
        }
    }
    void *result = current->start;
    current->start += size;
    return result;
}

void my_free(void *ptr) {
    if (ptr < heap || ptr >= heap + HEAP_SIZE) {
        printf("Invalid pointer!\n");
        exit(1);
    }
    block *current = (block*)ptr;
    --current->start;
}

int main() {
    init();
    void *p1 = my_malloc(10);
    void *p2 = my_malloc(20);
    void *p3 = my_malloc(30);
    printf("Allocated %d bytes at %p\n", 10, p1);
    printf("Allocated %d bytes at %p\n", 20, p2);
    printf("Allocated %d bytes at %p\n", 30, p3);
    my_free(p1);
    my_free(p3);
    my_free(p2);
    return 0;
}