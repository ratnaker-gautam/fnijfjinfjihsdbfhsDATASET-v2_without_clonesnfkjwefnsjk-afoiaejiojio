//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_HEAP_SIZE 1024
#define MAX_OBJECT_SIZE 1024

typedef struct {
    int id;
    char name[50];
} object_t;

typedef struct {
    int capacity;
    int size;
    object_t** heap;
} heap_t;

void* mem_alloc(size_t size) {
    void* mem = malloc(size);
    if (mem == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    return mem;
}

void mem_free(void* mem) {
    free(mem);
}

heap_t* heap_create(int capacity) {
    heap_t* heap = (heap_t*) mem_alloc(sizeof(heap_t));
    heap->capacity = capacity;
    heap->size = 0;
    heap->heap = (object_t**) mem_alloc(capacity * sizeof(object_t*));
    return heap;
}

void heap_insert(heap_t* heap, object_t* obj) {
    assert(heap->size < heap->capacity);
    heap->heap[heap->size] = obj;
    heap->size++;
    bubble_up(heap, heap->size - 1);
}

object_t* heap_delete(heap_t* heap) {
    assert(heap->size > 0);
    object_t* obj = heap->heap[0];
    heap->heap[0] = heap->heap[heap->size - 1];
    heap->size--;
    sink_down(heap, 0);
    return obj;
}

void heap_print(heap_t* heap) {
    printf("Heap: ");
    for (int i = 0; i < heap->size; i++) {
        printf("%d: %s\n", heap->heap[i]->id, heap->heap[i]->name);
    }
}

void bubble_up(heap_t* heap, int index) {
    while (index > 0 && heap->heap[index * 2 + 1]->id > heap->heap[index * 2]->id) {
        swap(heap, index * 2 + 1, index * 2);
        index -= 1;
    }
}

void sink_down(heap_t* heap, int index) {
    while (2 * index + 1 < heap->size && heap->heap[2 * index + 1]->id > heap->heap[index]->id) {
        swap(heap, 2 * index + 1, index);
        index = 2 * index + 1;
    }
}

void swap(heap_t* heap, int index1, int index2) {
    object_t* temp = heap->heap[index1];
    heap->heap[index1] = heap->heap[index2];
    heap->heap[index2] = temp;
}

int main() {
    heap_t* heap = heap_create(10);
    object_t* obj1 = (object_t*) mem_alloc(sizeof(object_t));
    obj1->id = 1;
    strcpy(obj1->name, "John");
    heap_insert(heap, obj1);

    object_t* obj2 = (object_t*) mem_alloc(sizeof(object_t));
    obj2->id = 2;
    strcpy(obj2->name, "Jane");
    heap_insert(heap, obj2);

    object_t* obj3 = (object_t*) mem_alloc(sizeof(object_t));
    obj3->id = 3;
    strcpy(obj3->name, "Bob");
    heap_insert(heap, obj3);

    object_t* obj4 = (object_t*) mem_alloc(sizeof(object_t));
    obj4->id = 4;
    strcpy(obj4->name, "Alice");
    heap_insert(heap, obj4);

    heap_print(heap);

    object_t* obj = heap_delete(heap);
    printf("Deleted object: %d - %s\n", obj->id, obj->name);

    heap_print(heap);

    return 0;
}