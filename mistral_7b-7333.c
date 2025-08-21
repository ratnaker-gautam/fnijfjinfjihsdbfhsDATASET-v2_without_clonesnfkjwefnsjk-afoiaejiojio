//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Block {
    size_t size;
    void *data;
    struct Block *next;
    struct Block *prev;
} Block;

Block *head = NULL;
Block *tail = NULL;

void print_memory() {
    Block *current = head;
    printf("\nMemory blocks:\n");
    while (current != NULL) {
        printf("Block address: %p, Size: %ld, Data: %p\n", current, current->size, current->data);
        current = current->next;
    }
}

void free_block(Block *block) {
    if (block->next != NULL) {
        block->next->prev = block->prev;
    }
    if (block->prev != NULL) {
        block->prev->next = block->next;
    } else {
        head = block->next;
    }

    free(block);
}

void *recursive_malloc(size_t size) {
    if (size == 0) {
        return NULL;
    }

    Block *new_block = (Block *) malloc(sizeof(Block) + size);
    if (new_block == NULL) {
        printf("Error: Could not allocate memory\n");
        return NULL;
    }

    new_block->size = size;
    new_block->data = (void *) ((char *) new_block + sizeof(Block));
    new_block->next = NULL;
    new_block->prev = tail;

    if (tail != NULL) {
        tail->next = new_block;
    }
    tail = new_block;

    if (head == NULL) {
        head = new_block;
    }

    print_memory();
    return new_block->data;
}

void recursive_free(void *ptr) {
    if (ptr == NULL) {
        return;
    }

    Block *block = (Block *) ((char *) ptr - sizeof(Block));
    free_block(block);
    print_memory();
}

int main() {
    int *a = (int *) recursive_malloc(sizeof(int) * 5);
    int *b = (int *) recursive_malloc(sizeof(int) * 10);
    int *c = (int *) recursive_malloc(sizeof(int) * 15);

    if (a == NULL || b == NULL || c == NULL) {
        printf("Error: Could not allocate memory\n");
        recursive_free(a);
        recursive_free(b);
        recursive_free(c);
        return 1;
    }

    memset(a, 0, sizeof(int) * 5);
    memset(b, 0, sizeof(int) * 10);
    memset(c, 0, sizeof(int) * 15);

    printf("Memory allocated successfully\n");

    recursive_free(c);
    recursive_free(b);
    recursive_free(a);

    return 0;
}