//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEAP_SIZE 1024
#define MAX_STR_LEN 1024

typedef struct heap_node {
    char *str;
    size_t len;
    size_t heap_size;
    struct heap_node *parent;
    struct heap_node *left;
    struct heap_node *right;
} heap_node_t;

typedef struct heap {
    heap_node_t *root;
    size_t heap_size;
} heap_t;

void init_heap(heap_t *heap) {
    heap->root = NULL;
    heap->heap_size = 0;
}

heap_node_t *alloc_heap_node(const char *str, size_t len) {
    heap_node_t *node = (heap_node_t *)malloc(sizeof(heap_node_t));
    node->str = str;
    node->len = len;
    node->heap_size = 0;
    node->parent = NULL;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void free_heap_node(heap_node_t *node) {
    free(node->str);
    free(node);
}

void insert_heap(heap_t *heap, const char *str, size_t len) {
    heap_node_t *node = alloc_heap_node(str, len);
    if (heap->root == NULL) {
        heap->root = node;
        heap->heap_size = 1;
    } else {
        insert_heap_node(heap, node);
    }
}

void insert_heap_node(heap_t *heap, heap_node_t *node) {
    if (heap->root == NULL) {
        heap->root = node;
        heap->heap_size = 1;
    } else {
        size_t parent_heap_size = heap->root->heap_size;
        if (parent_heap_size > node->heap_size) {
            node->parent = heap->root;
            node->left = heap->root;
            heap->root = node;
            heap->root->left = node;
            heap->heap_size++;
        } else {
            insert_heap_node(heap, node);
        }
    }
}

void print_heap(heap_t *heap) {
    if (heap->root == NULL) {
        printf("Heap is empty\n");
        return;
    }
    printf("Heap: ");
    print_heap_node(heap->root);
    printf("\n");
}

void print_heap_node(heap_node_t *node) {
    if (node == NULL) {
        return;
    }
    printf("%s (%zu) ", node->str, node->len);
    print_heap_node(node->left);
    print_heap_node(node->right);
    printf("\n");
}

int main() {
    heap_t *heap = malloc(sizeof(heap_t));
    init_heap(heap);

    char str1[] = "Hello, world!";
    size_t len1 = strlen(str1);
    insert_heap(heap, str1, len1);

    char str2[] = "How are you?";
    size_t len2 = strlen(str2);
    insert_heap(heap, str2, len2);

    char str3[] = "I am fine, thank you.";
    size_t len3 = strlen(str3);
    insert_heap(heap, str3, len3);

    print_heap(heap);

    return 0;
}