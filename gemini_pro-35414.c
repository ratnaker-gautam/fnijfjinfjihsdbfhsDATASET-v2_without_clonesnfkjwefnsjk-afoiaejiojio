//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char data;
    struct node *left;
    struct node *right;
} node;

typedef struct heap {
    int size;
    node **nodes;
} heap;

heap *create_heap(int size) {
    heap *h = malloc(sizeof(heap));
    h->size = size;
    h->nodes = malloc(sizeof(node *) * size);
    return h;
}

void swap(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(heap *h, int i) {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;

    if (left < h->size && h->nodes[left]->data < h->nodes[i]->data) {
        smallest = left;
    }

    if (right < h->size && h->nodes[right]->data < h->nodes[smallest]->data) {
        smallest = right;
    }

    if (smallest != i) {
        swap(&h->nodes[i], &h->nodes[smallest]);
        min_heapify(h, smallest);
    }
}

node *extract_min(heap *h) {
    node *min = h->nodes[0];
    h->nodes[0] = h->nodes[h->size - 1];
    h->size--;
    min_heapify(h, 0);
    return min;
}

void insert_node(heap *h, node *n) {
    int i = h->size;
    h->nodes[i] = n;
    h->size++;

    while (i > 0 && h->nodes[i]->data < h->nodes[(i - 1) / 2]->data) {
        swap(&h->nodes[i], &h->nodes[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

heap *build_heap(node **nodes, int size) {
    heap *h = create_heap(size);
    for (int i = 0; i < size; i++) {
        insert_node(h, nodes[i]);
    }
    return h;
}

node *create_node(char data) {
    node *n = malloc(sizeof(node));
    n->data = data;
    n->left = NULL;
    n->right = NULL;
    return n;
}

node *huffman_tree(heap *h) {
    while (h->size > 1) {
        node *left = extract_min(h);
        node *right = extract_min(h);

        node *parent = create_node('$');
        parent->left = left;
        parent->right = right;

        insert_node(h, parent);
    }

    return extract_min(h);
}

void print_huffman_code(node *root, char *code, int length) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->data, code);
        return;
    }

    print_huffman_code(root->left, strcat(code, "0"), length + 1);
    print_huffman_code(root->right, strcat(code, "1"), length + 1);
}

int main() {
    char *input = "ABCD";
    int frequencies[] = {1, 2, 3, 4};

    int size = strlen(input);

    node **nodes = malloc(sizeof(node *) * size);
    for (int i = 0; i < size; i++) {
        nodes[i] = create_node(input[i]);
        nodes[i]->data = frequencies[i];
    }

    heap *h = build_heap(nodes, size);

    node *root = huffman_tree(h);

    char code[100];
    print_huffman_code(root, code, 0);

    return 0;
}