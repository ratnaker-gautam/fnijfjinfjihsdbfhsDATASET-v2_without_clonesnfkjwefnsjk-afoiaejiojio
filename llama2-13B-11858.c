//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_HEAP_SIZE 1024
#define MAX_OBJ_SIZE 128

typedef struct {
    void* data;
    size_t size;
} Object;

typedef struct {
    Object* heap;
    size_t heap_size;
    size_t heap_capacity;
} Heap;

Heap* create_heap(size_t capacity) {
    Heap* heap = malloc(sizeof(Heap));
    heap->heap_size = 0;
    heap->heap_capacity = capacity;
    heap->heap = calloc(capacity, sizeof(Object));
    return heap;
}

void destroy_heap(Heap* heap) {
    free(heap->heap);
    free(heap);
}

void insert_object(Heap* heap, void* data, size_t size) {
    assert(heap->heap_size < heap->heap_capacity);
    Object* obj = heap->heap + heap->heap_size++;
    obj->data = data;
    obj->size = size;
    bubble_up(heap, heap->heap_size - 1);
}

void* extract_object(Heap* heap) {
    assert(heap->heap_size > 0);
    void* data = heap->heap[0].data;
    size_t size = heap->heap[0].size;
    heap->heap[0] = heap->heap[heap->heap_size - 1];
    heap->heap_size--;
    bubble_down(heap, 0);
    return data;
}

size_t heap_size(Heap* heap) {
    return heap->heap_size;
}

void bubble_up(Heap* heap, size_t index) {
    size_t parent_index = (index - 1) / 2;
    Object* parent = heap->heap + parent_index;
    if (parent->size > heap->heap[index].size) {
        heap->heap[parent_index] = heap->heap[index];
        heap->heap[index] = heap->heap[parent_index];
        parent_index = (parent_index - 1) / 2;
        bubble_up(heap, parent_index);
    }
}

void bubble_down(Heap* heap, size_t index) {
    size_t child_index = 2 * index + 1;
    if (child_index < heap->heap_size && heap->heap[child_index].size > heap->heap[index].size) {
        heap->heap[index] = heap->heap[child_index];
        heap->heap[child_index] = heap->heap[index];
        index = child_index;
        bubble_down(heap, index);
    }
}

int main() {
    Heap* heap = create_heap(MAX_HEAP_SIZE);
    void* data = malloc(MAX_OBJ_SIZE);
    size_t size = MAX_OBJ_SIZE;
    insert_object(heap, data, size);
    void* extracted_data = extract_object(heap);
    free(extracted_data);
    destroy_heap(heap);
    return 0;
}