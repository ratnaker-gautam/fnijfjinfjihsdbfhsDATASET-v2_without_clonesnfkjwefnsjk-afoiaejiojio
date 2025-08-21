//Falcon-180B DATASET v1.0 Category: Memory management ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    void *ptr;
    size_t size;
} block_t;

block_t heap[MAX_SIZE];
int top = -1;

void init() {
    top = 0;
    memset(heap, 0, sizeof(heap));
}

void *malloc(size_t size) {
    if (top == MAX_SIZE - 1) {
        printf("Heap is full. Cannot allocate memory.\n");
        return NULL;
    }

    block_t *new_block = &heap[++top];
    new_block->ptr = malloc(size);
    new_block->size = size;

    return new_block->ptr;
}

void free(void *ptr) {
    int i;
    for (i = 0; i <= top; i++) {
        if (heap[i].ptr == ptr) {
            free(heap[i].ptr);
            heap[i].ptr = NULL;
            heap[i].size = 0;
            break;
        }
    }
}

int main() {
    init();

    int *p1 = (int *)malloc(sizeof(int));
    *p1 = 10;

    char *p2 = (char *)malloc(sizeof(char) * 10);
    strcpy(p2, "Hello World");

    printf("Value of p1: %d\n", *p1);
    printf("Value of p2: %s\n", p2);

    free(p1);
    free(p2);

    return 0;
}