//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define HEAP_SIZE 100000

typedef struct {
    size_t size;
    bool is_allocated;
} block_t;

block_t heap[HEAP_SIZE];
size_t total_allocated = 0;
size_t max_allocated = 0;

void init() {
    for (int i = 0; i < HEAP_SIZE; i++) {
        heap[i].size = 0;
        heap[i].is_allocated = false;
    }
}

void* my_malloc(size_t size) {
    if (total_allocated + size > max_allocated) {
        max_allocated = total_allocated + size;
    }
    for (int i = 0; i < HEAP_SIZE; i++) {
        if (!heap[i].is_allocated && heap[i].size >= size) {
            heap[i].is_allocated = true;
            heap[i].size = size;
            total_allocated += size;
            return (void*) ((char*) &heap[i] + sizeof(block_t));
        }
    }
    return NULL;
}

void my_free(void* ptr) {
    block_t* block = (block_t*) ((char*) ptr - sizeof(block_t));
    block->is_allocated = false;
    total_allocated -= block->size;
}

void print_stats() {
    printf("Total allocated: %zu bytes\n", total_allocated);
    printf("Max allocated: %zu bytes\n", max_allocated);
}

int main() {
    init();

    void* ptr1 = my_malloc(10);
    void* ptr2 = my_malloc(20);
    void* ptr3 = my_malloc(30);

    printf("Allocated %zu bytes\n", 10);
    print_stats();

    my_free(ptr1);

    printf("Allocated %zu bytes\n", 20);
    print_stats();

    my_free(ptr2);

    printf("Allocated %zu bytes\n", 30);
    print_stats();

    my_free(ptr3);

    return 0;
}