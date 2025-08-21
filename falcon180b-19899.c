//Falcon-180B DATASET v1.0 Category: Memory management ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define HEAP_SIZE 100000 // size of the heap
#define OBJECT_SIZE 100 // size of each object

typedef struct {
    void* object;
    size_t size;
    bool is_free;
} HeapObject;

HeapObject* heap;
size_t current_size;

void init_heap() {
    current_size = 0;
    heap = (HeapObject*)malloc(HEAP_SIZE * sizeof(HeapObject));
    if (heap == NULL) {
        printf("Error: failed to allocate memory for heap\n");
        exit(1);
    }
    for (int i = 0; i < HEAP_SIZE; i++) {
        heap[i].object = NULL;
        heap[i].size = 0;
        heap[i].is_free = true;
    }
}

void* my_malloc(size_t size) {
    if (current_size + size > HEAP_SIZE) {
        printf("Error: out of memory\n");
        exit(1);
    }
    for (int i = 0; i < HEAP_SIZE; i++) {
        if (heap[i].is_free && heap[i].size >= size) {
            heap[i].is_free = false;
            heap[i].size = size;
            return heap[i].object;
        }
    }
    heap[current_size].object = malloc(size);
    heap[current_size].size = size;
    heap[current_size].is_free = false;
    current_size++;
    return heap[current_size - 1].object;
}

void my_free(void* ptr) {
    for (int i = 0; i < HEAP_SIZE; i++) {
        if (heap[i].object == ptr &&!heap[i].is_free) {
            heap[i].is_free = true;
            return;
        }
    }
    printf("Error: trying to free unallocated memory\n");
    exit(1);
}

int main() {
    init_heap();
    void* a = my_malloc(OBJECT_SIZE);
    void* b = my_malloc(OBJECT_SIZE);
    void* c = my_malloc(OBJECT_SIZE);
    memset(a, 0xAA, OBJECT_SIZE);
    memset(b, 0xBB, OBJECT_SIZE);
    memset(c, 0xCC, OBJECT_SIZE);
    my_free(a);
    my_free(c);
    memset(b, 0xDD, OBJECT_SIZE);
    my_free(b);
    return 0;
}