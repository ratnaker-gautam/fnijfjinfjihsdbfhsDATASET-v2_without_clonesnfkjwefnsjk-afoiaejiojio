//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_HEAP_SIZE 100
#define MAX_STR_LEN 50

typedef struct heap_node {
    char *str;
    size_t len;
    size_t heap_index;
} heap_node_t;

typedef struct heap {
    heap_node_t *arr;
    size_t capacity;
    size_t size;
} heap_t;

void *mem_alloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Memory allocation failed : (%zu bytes)\n", size);
        exit(1);
    }
    return ptr;
}

void mem_free(void *ptr) {
    free(ptr);
}

heap_t *heap_create(size_t capacity) {
    heap_t *heap = (heap_t *)mem_alloc(sizeof(heap_t));
    heap->arr = (heap_node_t *)mem_alloc(capacity * sizeof(heap_node_t));
    heap->capacity = capacity;
    heap->size = 0;
    return heap;
}

void heap_insert(heap_t *heap, char *str, size_t len) {
    heap_node_t *new_node = (heap_node_t *)mem_alloc(sizeof(heap_node_t));
    new_node->str = str;
    new_node->len = len;
    new_node->heap_index = heap->size++;
    heap->arr[new_node->heap_index] = *new_node;
    bubble_up(heap, new_node);
}

void heap_delete(heap_t *heap, size_t index) {
    heap_node_t *node = &heap->arr[index];
    if (node->heap_index == 0) {
        printf("Error: Trying to delete root node\n");
        exit(1);
    }
    heap->arr[node->heap_index] = heap->arr[node->heap_index - 1];
    heap->arr[node->heap_index - 1].heap_index = node->heap_index;
    heap->size--;
    free(node);
}

void bubble_up(heap_t *heap, heap_node_t *node) {
    size_t parent_index = (node->heap_index - 1) / 2;
    if (heap->arr[parent_index].len > heap->arr[node->heap_index].len) {
        heap->arr[parent_index].heap_index = node->heap_index;
        heap->arr[node->heap_index].heap_index = parent_index;
        bubble_up(heap, &heap->arr[parent_index]);
    }
}

int main() {
    heap_t *heap = heap_create(MAX_HEAP_SIZE);
    char str[] = "I love you more than pizza";
    size_t len = strlen(str);
    heap_insert(heap, str, len);
    printf("Heap: %s\n", heap->arr[0].str);
    heap_delete(heap, 0);
    printf("Heap: %s\n", heap->arr[0].str);
    return 0;
}