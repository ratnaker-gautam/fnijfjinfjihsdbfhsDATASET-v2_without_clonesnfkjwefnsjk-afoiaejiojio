//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct node {
    char c;
    int freq;
    struct node *left, *right;
} node;

typedef struct heap {
    int size;
    node **nodes;
} heap;

node *new_node(char c, int freq) {
    node *n = malloc(sizeof(node));
    n->c = c;
    n->freq = freq;
    n->left = n->right = NULL;
    return n;
}

heap *new_heap(int size) {
    heap *h = malloc(sizeof(heap));
    h->size = 0;
    h->nodes = malloc(sizeof(node*) * size);
    return h;
}

void heap_insert(heap *h, node *n) {
    int i = h->size++;
    while (i > 0 && n->freq < h->nodes[(i - 1) / 2]->freq) {
        h->nodes[i] = h->nodes[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    h->nodes[i] = n;
}

node *heap_extract_min(heap *h) {
    int i, j, min_idx;
    node *min = h->nodes[0];
    h->nodes[0] = h->nodes[--h->size];
    i = 0;
    while (i < h->size / 2) {
        j = i * 2 + 1;
        min_idx = j;
        if (j + 1 < h->size && h->nodes[j + 1]->freq < h->nodes[j]->freq)
            min_idx = j + 1;
        if (h->nodes[min_idx]->freq < h->nodes[i]->freq) {
            node *temp = h->nodes[i];
            h->nodes[i] = h->nodes[min_idx];
            h->nodes[min_idx] = temp;
            i = min_idx;
        } else
            break;
    }
    return min;
}

node *build_tree(heap *h) {
    while (h->size > 1) {
        node *left = heap_extract_min(h);
        node *right = heap_extract_min(h);
        node *parent = new_node('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        heap_insert(h, parent);
    }
    return heap_extract_min(h);
}

void print_codes(node *root, char *code, int len) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->c, code);
        return;
    }
    char new_code[len + 1];
    strcpy(new_code, code);
    new_code[len] = '0';
    print_codes(root->left, new_code, len + 1);
    new_code[len] = '1';
    print_codes(root->right, new_code, len + 1);
}

void huffman_encode(char *str) {
    int i, freq[256] = {0};
    for (i = 0; str[i] != '\0'; i++)
        freq[str[i]]++;
    heap *h = new_heap(256);
    for (i = 0; i < 256; i++)
        if (freq[i] > 0)
            heap_insert(h, new_node(i, freq[i]));
    node *root = build_tree(h);
    char code[1000];
    print_codes(root, code, 0);
}

int main() {
    char str[] = "This is an example of Huffman coding";
    huffman_encode(str);
    return 0;
}