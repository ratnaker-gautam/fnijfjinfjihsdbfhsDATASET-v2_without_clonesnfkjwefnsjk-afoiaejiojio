//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_HEAP_SIZE 1024
#define MAX_OBJ_SIZE 1024

typedef struct {
    void* data;
    size_t size;
} obj_t;

typedef struct {
    obj_t* heap[MAX_HEAP_SIZE];
    size_t capacity;
    size_t size;
} heap_t;

void init_heap(heap_t* h) {
    h->capacity = MAX_HEAP_SIZE;
    h->size = 0;
    memset(h->heap, 0, sizeof(obj_t*) * MAX_HEAP_SIZE);
}

void insert_heap(heap_t* h, obj_t* obj) {
    assert(h->size < h->capacity);
    h->heap[h->size] = obj;
    h->size++;
    percolate_up(h, h->size - 1);
}

void percolate_up(heap_t* h, size_t index) {
    size_t parent = (index - 1) / 2;
    if (h->heap[parent]->size > h->heap[index]->size) {
        h->heap[index] = h->heap[parent];
        h->heap[parent] = NULL;
        percolate_up(h, index);
    }
}

void delete_min(heap_t* h) {
    assert(h->size > 0);
    obj_t* min_obj = h->heap[0];
    h->heap[0] = h->heap[h->size - 1];
    h->heap[h->size - 1] = min_obj;
    h->size--;
    percolate_down(h, 0);
}

void percolate_down(heap_t* h, size_t index) {
    size_t child = (index * 2) + 1;
    if (child < h->size && h->heap[child]->size > h->heap[index]->size) {
        percolate_down(h, child);
    }
    if (child + 1 < h->size && h->heap[child + 1]->size > h->heap[index]->size) {
        percolate_down(h, index);
    }
}

int main() {
    heap_t* h = malloc(sizeof(heap_t));
    init_heap(h);

    obj_t* obj1 = malloc(sizeof(obj_t));
    obj1->data = "Hello, World!";
    obj1->size = strlen(obj1->data) + 1;
    insert_heap(h, obj1);

    obj_t* obj2 = malloc(sizeof(obj_t));
    obj2->data = "This is a test.";
    obj2->size = strlen(obj2->data) + 1;
    insert_heap(h, obj2);

    delete_min(h);

    printf("Deleted object: %s\n", h->heap[0]->data);

    return 0;
}