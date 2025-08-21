//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEAP_SIZE 10000 // Size of the heap

// Node structure for the free list
typedef struct node {
    size_t size; // Size of the block
    int free; // Flag indicating whether this block is available or not
    struct node *next; // Pointer to the next block in the free list
} Node;

Node *freeList = (void*)0; // Initialize the free list to NULL

// Function to initialize the heap
void init() {
    char *heap = (char*)malloc(HEAP_SIZE); // Allocate memory for the heap
    if (heap == NULL) {
        printf("Error: Failed to allocate memory for the heap.\n");
        exit(1);
    }
    freeList = (Node*)heap; // Set the first block as the free list
    freeList->size = HEAP_SIZE - sizeof(Node);
    freeList->free = 1;
    freeList->next = NULL;
}

// Function to get a block of memory from the heap
void *malloc(size_t size) {
    Node *current = freeList;
    while (current!= NULL && current->size < size) {
        current = current->next;
    }
    if (current == NULL) {
        printf("Error: No memory available.\n");
        return NULL;
    }
    if (current->size == size) {
        current->free = 0;
        return (void*)(++current);
    } else {
        Node *newBlock = (void*)((char*)current + size);
        newBlock->size = current->size - size - sizeof(Node);
        newBlock->free = 1;
        newBlock->next = current->next;
        current->size = size;
        current->free = 0;
        return (void*)(++current);
    }
}

// Function to free a block of memory
void free(void *ptr) {
    if (ptr == NULL) {
        return;
    }
    Node *block = (Node*)((char*)ptr - sizeof(Node));
    block->free = 1;
}

// Main function
int main() {
    init(); // Initialize the heap

    int *a = (int*)malloc(sizeof(int));
    *a = 42;

    int *b = (int*)malloc(sizeof(int));
    *b = 13;

    int *c = (int*)malloc(sizeof(int));
    *c = 7;

    printf("a = %d, b = %d, c = %d\n", *a, *b, *c);

    free(a);
    free(b);
    free(c);

    return 0;
}