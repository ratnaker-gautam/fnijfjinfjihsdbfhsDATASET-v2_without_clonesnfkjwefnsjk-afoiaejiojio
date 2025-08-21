//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MEMORY_SIZE (1024 * 1024) // 1 MB

struct happy_memory {
    void* data;
    size_t size;
    struct happy_memory* next;
};

struct happy_heap {
    struct happy_memory* head;
    struct happy_memory* tail;
};

void init_happy_heap(struct happy_heap* heap) {
    heap->head = NULL;
    heap->tail = NULL;
}

void* alloc_happy_memory(struct happy_heap* heap, size_t size) {
    struct happy_memory* new_mem = malloc(size);
    if (new_mem == NULL) {
        printf("Error: Out of memory! :(");
        return NULL;
    }

    new_mem->data = malloc(size);
    if (new_mem->data == NULL) {
        free(new_mem);
        printf("Error: Out of memory! :(");
        return NULL;
    }

    new_mem->size = size;
    new_mem->next = NULL;

    if (heap->head == NULL) {
        heap->head = new_mem;
        heap->tail = new_mem;
    } else {
        heap->tail->next = new_mem;
        heap->tail = new_mem;
    }

    return new_mem->data;
}

void free_happy_memory(struct happy_heap* heap, void* mem) {
    struct happy_memory* node = heap->head;
    struct happy_memory* prev = NULL;

    while (node != NULL) {
        if (node->data == mem) {
            if (prev == NULL) {
                heap->head = node->next;
            } else {
                prev->next = node->next;
            }

            free(node->data);
            free(node);
            return;
        }

        prev = node;
        node = node->next;
    }

    printf("Error: Memory not found! :(");
}

int main() {
    struct happy_heap heap;
    init_happy_heap(&heap);

    void* p1 = alloc_happy_memory(&heap, 100);
    void* p2 = alloc_happy_memory(&heap, 200);
    void* p3 = alloc_happy_memory(&heap, 300);

    printf("p1: %p, p2: %p, p3: %p\n", p1, p2, p3);

    free_happy_memory(&heap, p1);
    free_happy_memory(&heap, p2);
    free_happy_memory(&heap, p3);

    return 0;
}