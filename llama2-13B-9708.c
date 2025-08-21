//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_HEAP_SIZE 1024
#define MAX_STR_LEN 1024

typedef struct heap_node {
    char *str;
    size_t len;
    struct heap_node *parent;
    struct heap_node *child_left;
    struct heap_node *child_right;
} heap_node_t;

typedef struct heap {
    heap_node_t *root;
    size_t heap_size;
} heap_t;

void init_heap(heap_t *h);
void insert_str(heap_t *h, char *str);
void delete_min(heap_t *h);
void print_heap(heap_t *h);

int main() {
    heap_t *h = malloc(sizeof(heap_t));
    init_heap(h);

    char *str1 = "Hello, world!";
    char *str2 = "The quick brown fox jumps over the lazy dog.";
    char *str3 = "The rain in Spain stays mainly in the plain.";

    insert_str(h, str1);
    insert_str(h, str2);
    insert_str(h, str3);

    while (h->heap_size > 0) {
        delete_min(h);
    }

    print_heap(h);

    return 0;
}

void init_heap(heap_t *h) {
    h->root = NULL;
    h->heap_size = 0;
}

void insert_str(heap_t *h, char *str) {
    heap_node_t *node = malloc(sizeof(heap_node_t));
    node->str = str;
    node->len = strlen(str);
    node->parent = NULL;
    node->child_left = NULL;
    node->child_right = NULL;

    if (h->heap_size == 0) {
        h->root = node;
    } else {
        heap_node_t *parent = h->root;
        while (parent->child_left != NULL) {
            parent = parent->child_left;
        }
        parent->child_left = node;
    }

    h->heap_size++;
}

void delete_min(heap_t *h) {
    if (h->heap_size == 0) {
        return;
    }

    heap_node_t *min = h->root;
    h->root = min->child_left;
    min->child_left = NULL;

    if (h->root != NULL) {
        h->root->parent = NULL;
    }

    free(min);
    h->heap_size--;
}

void print_heap(heap_t *h) {
    if (h->heap_size == 0) {
        printf("Heap is empty.\n");
        return;
    }

    printf("Heap: ");
    print_node(h->root);
    printf("\n");

    for (heap_node_t *node = h->root->child_left; node != NULL; node = node->child_left) {
        print_node(node);
    }
}

void print_node(heap_node_t *node) {
    printf("%s (%zu)", node->str, node->len);
}