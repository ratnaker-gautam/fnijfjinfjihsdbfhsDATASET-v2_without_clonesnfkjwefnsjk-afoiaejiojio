//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int frequency;
    char character;
    struct node *left;
    struct node *right;
} node;

typedef struct heap {
    int size;
    node **nodes;
} heap;

node *create_node(int frequency, char character) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->frequency = frequency;
    new_node->character = character;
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
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;

    if (left < h->size && h->nodes[left]->frequency < h->nodes[smallest]->frequency) {
        smallest = left;
    }

    if (right < h->size && h->nodes[right]->frequency < h->nodes[smallest]->frequency) {
        smallest = right;
    }

    if (smallest != i) {
        swap_nodes(&h->nodes[i], &h->nodes[smallest]);
        min_heapify(h, smallest);
    }
}

node *extract_min(heap *h) {
    if (h->size == 0) {
        return NULL;
    }

    node *min_node = h->nodes[0];
    h->nodes[0] = h->nodes[h->size - 1];
    h->size--;
    min_heapify(h, 0);

    return min_node;
}

void insert_node(heap *h, node *n) {
    h->nodes[h->size] = n;
    h->size++;

    int i = h->size - 1;
    while (i > 0 && h->nodes[(i - 1) / 2]->frequency > n->frequency) {
        swap_nodes(&h->nodes[i], &h->nodes[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

heap *build_heap(node **nodes, int size) {
    heap *h = create_heap(size);

    for (int i = 0; i < size; i++) {
        insert_node(h, nodes[i]);
    }

    for (int i = (h->size - 1) / 2; i >= 0; i--) {
        min_heapify(h, i);
    }

    return h;
}

node *huffman_tree(node **nodes, int size) {
    heap *h = build_heap(nodes, size);

    while (h->size > 1) {
        node *left = extract_min(h);
        node *right = extract_min(h);

        node *new_node = create_node(left->frequency + right->frequency, '\0');
        new_node->left = left;
        new_node->right = right;

        insert_node(h, new_node);
    }

    return extract_min(h);
}

void print_codes(node *root, char *code, int size) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->character, code);
        return;
    }

    char new_code[size + 1];
    strcpy(new_code, code);
    new_code[size] = '0';
    print_codes(root->left, new_code, size + 1);

    strcpy(new_code, code);
    new_code[size] = '1';
    print_codes(root->right, new_code, size + 1);
}

int main() {
    char *input = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int frequencies[] = {5, 9, 12, 13, 16, 45, 50, 52, 60, 66, 72, 78, 85, 90, 100, 104, 108, 112, 119, 125, 130, 134, 141, 147, 152};
    int size = strlen(input);

    node **nodes = (node **)malloc(sizeof(node *) * size);
    for (int i = 0; i < size; i++) {
        nodes[i] = create_node(frequencies[i], input[i]);
    }

    node *root = huffman_tree(nodes, size);
    char code[size];
    print_codes(root, code, 0);

    return 0;
}