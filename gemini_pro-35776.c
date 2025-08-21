//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: interoperable
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct node {
    char data;
    int freq;
    struct node *left;
    struct node *right;
} node;

typedef struct heap {
    int size;
    int capacity;
    node **array;
} heap;

heap *create_heap(int capacity) {
    heap *h = (heap *)malloc(sizeof(heap));
    h->size = 0;
    h->capacity = capacity;
    h->array = (node **)malloc(sizeof(node *) * capacity);
    return h;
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
    if (left < h->size && h->array[left]->freq < h->array[smallest]->freq) {
        smallest = left;
    }
    if (right < h->size && h->array[right]->freq < h->array[smallest]->freq) {
        smallest = right;
    }
    if (smallest != i) {
        swap_nodes(&h->array[i], &h->array[smallest]);
        min_heapify(h, smallest);
    }
}

node *extract_min(heap *h) {
    if (h->size == 0) {
        return NULL;
    }
    node *min = h->array[0];
    h->array[0] = h->array[h->size - 1];
    h->size--;
    min_heapify(h, 0);
    return min;
}

void insert_node(heap *h, node *n) {
    if (h->size == h->capacity) {
        h->capacity *= 2;
        h->array = (node **)realloc(h->array, sizeof(node *) * h->capacity);
    }
    h->array[h->size++] = n;
    int i = h->size - 1;
    while (i > 0 && h->array[i]->freq < h->array[(i - 1) / 2]->freq) {
        swap_nodes(&h->array[i], &h->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

node *build_huffman_tree(char *data, int *freq, int size) {
    heap *h = create_heap(size);
    for (int i = 0; i < size; i++) {
        if (freq[i] > 0) {
            node *n = (node *)malloc(sizeof(node));
            n->data = data[i];
            n->freq = freq[i];
            n->left = NULL;
            n->right = NULL;
            insert_node(h, n);
        }
    }
    while (h->size > 1) {
        node *left = extract_min(h);
        node *right = extract_min(h);
        node *parent = (node *)malloc(sizeof(node));
        parent->data = '\0';
        parent->freq = left->freq + right->freq;
        parent->left = left;
        parent->right = right;
        insert_node(h, parent);
    }
    return extract_min(h);
}

void print_codes(node *root, char *code, int top) {
    if (root == NULL) {
        return;
    }
    if (root->data != '\0') {
        printf("%c: ", root->data);
        for (int i = 0; i < top; i++) {
            printf("%c", code[i]);
        }
        printf("\n");
        return;
    }
    code[top] = '0';
    print_codes(root->left, code, top + 1);
    code[top] = '1';
    print_codes(root->right, code, top + 1);
}

void huffman_coding(char *data, int *freq, int size) {
    node *root = build_huffman_tree(data, freq, size);
    char code[100];
    print_codes(root, code, 0);
}

int main() {
    char data[] = "AAAAAAABBBCCCCCCCDDEEEEE";
    int freq[26] = {0};
    int size = strlen(data);
    for (int i = 0; i < size; i++) {
        freq[data[i] - 'A']++;
    }
    huffman_coding(data, freq, size);
    return 0;
}