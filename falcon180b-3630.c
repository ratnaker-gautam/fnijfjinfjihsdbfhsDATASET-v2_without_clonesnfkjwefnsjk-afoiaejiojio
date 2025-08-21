//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEAP_SIZE 100000 // Size of the heap

// Node structure for the linked list
typedef struct node {
    void* data;
    size_t size;
    struct node* next;
} node_t;

node_t* freelist = (void*)0; // Initialize freelist to NULL

// Function to initialize the heap
void init() {
    freelist = (node_t*)malloc(sizeof(node_t)); // Allocate memory for the first node
    freelist->data = (void*)malloc(HEAP_SIZE); // Allocate memory for the heap
    freelist->size = HEAP_SIZE;
    freelist->next = (void*)0;
}

// Function to allocate memory from the heap
void* malloc(size_t size) {
    node_t* current = freelist;
    while (current!= NULL && current->size < size) {
        current = current->next;
    }

    if (current == NULL) {
        printf("Out of memory!\n");
        exit(1);
    }

    void* result = (void*)((char*)current->data + current->size);
    current->size += size;

    return result;
}

// Function to free memory back to the heap
void free(void* ptr) {
    if (ptr == NULL) {
        return;
    }

    node_t* current = freelist;
    while (current!= NULL && current->data!= ptr) {
        current = current->next;
    }

    if (current == NULL) {
        printf("Invalid free!\n");
        exit(1);
    }

    current->size -= sizeof(node_t);
    void* data = (void*)((char*)current->data + current->size);
    free(data);
}

// Function to print the current state of the heap
void print_heap() {
    printf("Heap:\n");
    node_t* current = freelist;
    while (current!= NULL) {
        printf("  Size: %zu, Data: %p\n", current->size, current->data);
        current = current->next;
    }
}

int main() {
    init();

    void* a = malloc(10);
    void* b = malloc(20);
    void* c = malloc(30);

    print_heap();

    free(a);
    free(b);

    print_heap();

    return 0;
}