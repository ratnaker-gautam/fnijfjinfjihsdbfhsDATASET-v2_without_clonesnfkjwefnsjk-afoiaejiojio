//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_HEAP_SIZE 1024
#define MAX_OBJECT_SIZE 64

typedef struct {
    char *name;
    size_t size;
} object_t;

typedef struct {
    object_t *data;
    size_t capacity;
    size_t size;
} heap_t;

void init_heap(heap_t *heap) {
    heap->data = NULL;
    heap->capacity = 0;
    heap->size = 0;
}

void insert_object(heap_t *heap, object_t obj) {
    if (heap->size == heap->capacity) {
        // Heap is full, double capacity
        size_t new_capacity = heap->capacity * 2;
        heap->data = realloc(heap->data, new_capacity * sizeof(object_t));
        heap->capacity = new_capacity;
    }

    heap->data[heap->size] = obj;
    heap->size++;

    // Heapify the new object
    heapify(heap, heap->size - 1);
}

void heapify(heap_t *heap, size_t index) {
    size_t largest = index;
    size_t left = 2 * index + 1;
    size_t right = 2 * index + 2;

    // Heap property: parent is always greater than children
    if (left < heap->size && heap->data[left].size > heap->data[largest].size) {
        largest = left;
    }

    if (right < heap->size && heap->data[right].size > heap->data[largest].size) {
        largest = right;
    }

    // Swap the objects if necessary
    if (largest != index) {
        heap->data[index] = heap->data[largest];
        heap->data[largest] = heap->data[index];
    }
}

void print_heap(heap_t *heap) {
    for (size_t i = 0; i < heap->size; i++) {
        printf("%p: %s (%zu bytes)\n", heap->data[i].name, heap->data[i].name, heap->data[i].size);
    }
}

int main() {
    heap_t *heap = malloc(sizeof(heap_t));
    init_heap(heap);

    object_t obj1 = {"John", 16};
    object_t obj2 = {"Jane", 32};
    object_t obj3 = {"Bob", 48};

    insert_object(heap, obj1);
    insert_object(heap, obj2);
    insert_object(heap, obj3);

    print_heap(heap);

    // Test heap property
    printf("Heap property: %s (%zu bytes) should be greater than %s (%zu bytes)\n",
           heap->data[0].name, heap->data[0].size, heap->data[1].name, heap->data[1].size);

    return 0;
}