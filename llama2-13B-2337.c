//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_HEAP_SIZE 1024
#define MAX_OBJECT_SIZE 1024

typedef struct {
    int size;
    int capacity;
    void** data;
} heap_t;

typedef struct {
    char* name;
    void* value;
} object_t;

void* alloc(size_t size) {
    void* p = malloc(size);
    if (p == NULL) {
        printf("Out of memory! %zu\n", size);
        abort();
    }
    return p;
}

void free(void* p) {
    free(p);
}

heap_t* create_heap(size_t size) {
    heap_t* heap = (heap_t*) alloc(size);
    heap->size = 0;
    heap->capacity = size;
    heap->data = (void**) calloc(size, sizeof(void*));
    return heap;
}

void insert(heap_t* heap, object_t* obj) {
    if (heap->size == heap->capacity) {
        printf("Heap overflow! %zu\n", heap->capacity);
        abort();
    }
    heap->data[heap->size] = obj;
    heap->size++;
    percolate(heap, heap->size - 1);
}

void percolate(heap_t* heap, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap->data[parent] > heap->data[index]) {
            break;
        }
        swap(heap, parent, index);
        parent = (parent - 1) * 2 + 1;
        percolate(heap, parent);
    }
}

void swap(heap_t* heap, int parent, int child) {
    void* temp = heap->data[parent];
    heap->data[parent] = heap->data[child];
    heap->data[child] = temp;
}

void print_heap(heap_t* heap) {
    for (int i = 0; i < heap->size; i++) {
        printf("%p ", heap->data[i]);
    }
    printf("\n");
}

int main() {
    heap_t* heap = create_heap(MAX_HEAP_SIZE);
    object_t* obj1 = (object_t*) alloc(sizeof(object_t));
    obj1->name = "John";
    obj1->value = "Doe";
    insert(heap, obj1);
    object_t* obj2 = (object_t*) alloc(sizeof(object_t));
    obj2->name = "Jane";
    obj2->value = "Smith";
    insert(heap, obj2);
    object_t* obj3 = (object_t*) alloc(sizeof(object_t));
    obj3->name = "Bob";
    obj3->value = "Jones";
    insert(heap, obj3);
    print_heap(heap);
    free(obj1);
    free(obj2);
    free(obj3);
    return 0;
}