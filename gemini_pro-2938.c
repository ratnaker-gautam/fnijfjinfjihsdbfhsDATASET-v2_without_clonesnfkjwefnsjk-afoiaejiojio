//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LEN 20

typedef struct node {
    int freq;
    char ch;
    struct node *left, *right;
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

    if (left < h->size && h->nodes[left]->freq < h->nodes[smallest]->freq) {
        smallest = left;
    }

    if (right < h->size && h->nodes[right]->freq < h->nodes[smallest]->freq) {
        smallest = right;
    }

    if (smallest != i) {
        swap(&h->nodes[smallest], &h->nodes[i]);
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

void insert_into_heap(heap *h, node *n) {
    int i = h->size;
    h->nodes[i] = n;
    h->size++;

    while (i > 0 && h->nodes[(i - 1) / 2]->freq > h->nodes[i]->freq) {
        swap(&h->nodes[(i - 1) / 2], &h->nodes[i]);
        i = (i - 1) / 2;
    }
}

heap *build_heap(char *str, int len) {
    heap *h = create_heap(len);
    for (int i = 0; i < len; i++) {
        node *n = malloc(sizeof(node));
        n->freq = 1;
        n->ch = str[i];
        n->left = NULL;
        n->right = NULL;
        insert_into_heap(h, n);
    }
    return h;
}

node *build_huffman_tree(heap *h) {
    while (h->size > 1) {
        node *left = extract_min(h);
        node *right = extract_min(h);

        node *parent = malloc(sizeof(node));
        parent->freq = left->freq + right->freq;
        parent->ch = '\0';
        parent->left = left;
        parent->right = right;

        insert_into_heap(h, parent);
    }
    return extract_min(h);
}

void print_codes(node *root, char *code, int len) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->ch, code);
    } else {
        print_codes(root->left, strcat(code, "0"), len + 1);
        print_codes(root->right, strcat(code, "1"), len + 1);
    }
}

void huffman_encode(char *str, int len) {
    heap *h = build_heap(str, len);
    node *root = build_huffman_tree(h);

    char code[MAX_CODE_LEN];
    print_codes(root, code, 0);
}

int main() {
    char str[] = "this is a test";
    int len = strlen(str);

    huffman_encode(str, len);

    return 0;
}