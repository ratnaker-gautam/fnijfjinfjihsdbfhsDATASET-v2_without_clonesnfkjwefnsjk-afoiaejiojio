//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEAP_SIZE 1000

typedef struct {
    size_t size;
    int is_free;
} block_t;

block_t heap[HEAP_SIZE];
int free_list = 0;

void init() {
    int i;
    for (i = 0; i < HEAP_SIZE; i++) {
        heap[i].size = 0;
        heap[i].is_free = 1;
        free_list += 1;
    }
}

void *malloc(size_t size) {
    int i, j;
    block_t *current, *prev;

    if (free_list == 0) {
        printf("Out of memory\n");
        return NULL;
    }

    current = &heap[free_list - 1];
    while (current->size < size) {
        prev = current;
        current = current->is_free? NULL : current - 1;
    }

    if (current->size == size) {
        current->is_free = 0;
        free_list -= 1;
        return (void *) ((char *) current + sizeof(block_t));
    } else {
        current->size = size;
        free_list -= 1;
        return (void *) ((char *) current + sizeof(block_t));
    }
}

void free(void *ptr) {
    if (ptr < heap || ptr >= heap + HEAP_SIZE) {
        printf("Invalid pointer\n");
        return;
    }

    block_t *current = (block_t *) ptr - 1;
    current->is_free = 1;
    free_list += 1;
}

int main() {
    init();

    void *ptr1 = malloc(10);
    void *ptr2 = malloc(20);
    void *ptr3 = malloc(30);

    printf("Malloced %d bytes at %p\n", 10, ptr1);
    printf("Malloced %d bytes at %p\n", 20, ptr2);
    printf("Malloced %d bytes at %p\n", 30, ptr3);

    free(ptr1);
    free(ptr2);
    free(ptr3);

    return 0;
}