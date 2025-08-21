//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int freq;
    char ch;
    struct node *left, *right;
} node;

typedef struct heap {
    int size;
    node **nodes;
} heap;

node *create_node(char ch, int freq) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->ch = ch;
    new_node->freq = freq;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

heap *create_heap(int capacity) {
    heap *new_heap = (heap *)malloc(sizeof(heap));
    new_heap->size = 0;
    new_heap->nodes = (node **)malloc(sizeof(node *) * capacity);
    return new_heap;
}

void swap_nodes(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(heap *h, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < h->size && h->nodes[left]->freq < h->nodes[smallest]->freq)
        smallest = left;

    if (right < h->size && h->nodes[right]->freq < h->nodes[smallest]->freq)
        smallest = right;

    if (smallest != i) {
        swap_nodes(&h->nodes[i], &h->nodes[smallest]);
        min_heapify(h, smallest);
    }
}

node *extract_min(heap *h) {
    if (h->size <= 0)
        return NULL;

    node *min_node = h->nodes[0];
    h->nodes[0] = h->nodes[h->size - 1];
    h->size--;
    min_heapify(h, 0);

    return min_node;
}

void insert_node(heap *h, node *new_node) {
    int i = h->size;
    h->size++;

    while (i > 0 && h->nodes[(i - 1) / 2]->freq > new_node->freq) {
        h->nodes[i] = h->nodes[(i - 1) / 2];
        i = (i - 1) / 2;
    }

    h->nodes[i] = new_node;
}

node *huffman_tree(char *str, int n) {
    heap *h = create_heap(n);

    for (int i = 0; i < n; i++) {
        node *new_node = create_node(str[i], 1);
        insert_node(h, new_node);
    }

    while (h->size > 1) {
        node *left = extract_min(h);
        node *right = extract_min(h);

        node *new_node = create_node('-', left->freq + right->freq);
        new_node->left = left;
        new_node->right = right;

        insert_node(h, new_node);
    }

    return extract_min(h);
}

void print_codes(node *root, char *code, int top) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->ch, code);
        return;
    }

    code[top] = '0';
    print_codes(root->left, code, top + 1);
    code[top] = '1';
    print_codes(root->right, code, top + 1);
}

void huffman_encode(char *str, int n) {
    node *root = huffman_tree(str, n);
    char code[n];
    print_codes(root, code, 0);
}

int main() {
    char str[] = "hello world";
    int n = strlen(str);

    huffman_encode(str, n);

    return 0;
}