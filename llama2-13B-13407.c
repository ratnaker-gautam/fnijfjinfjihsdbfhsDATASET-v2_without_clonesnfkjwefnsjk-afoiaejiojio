//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_HEAP_SIZE 1024
#define BLOCK_SIZE 16

typedef struct {
    void* data;
    size_t size;
    struct node* next;
} node_t;

typedef struct {
    node_t* head;
    node_t* tail;
} heap_t;

void* malloc(size_t size) {
    void* data = malloc(size);
    if (!data) {
        printf("Memory allocation failed: %zu\n", size);
        return NULL;
    }
    return data;
}

void free(void* data) {
    free(data);
}

heap_t* create_heap(size_t size) {
    heap_t* heap = malloc(sizeof(heap_t));
    heap->head = NULL;
    heap->tail = NULL;
    return heap;
}

void enqueue(heap_t* heap, void* data, size_t size) {
    node_t* node = malloc(sizeof(node_t));
    node->data = data;
    node->size = size;
    if (heap->head == NULL) {
        heap->head = node;
        heap->tail = node;
    } else {
        heap->tail->next = node;
        heap->tail = node;
    }
    heap->tail->next = NULL;
}

void dequeue(heap_t* heap) {
    if (heap->head == NULL) {
        printf("Heap is empty\n");
        return;
    }
    void* data = heap->head->data;
    size_t size = heap->head->size;
    heap->head = heap->head->next;
    free(heap->head);
    if (heap->head == NULL) {
        heap->tail = NULL;
    }
}

int main() {
    heap_t* heap = create_heap(MAX_HEAP_SIZE);
    for (size_t i = 0; i < 10; i++) {
        void* data = malloc(BLOCK_SIZE);
        size_t size = rand() % BLOCK_SIZE;
        enqueue(heap, data, size);
    }
    while (heap->head != NULL) {
        dequeue(heap);
    }
    free(heap);
    return 0;
}