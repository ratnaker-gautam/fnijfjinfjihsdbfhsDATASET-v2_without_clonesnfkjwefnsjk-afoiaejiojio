//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR_COUNT 256

typedef struct node {
    int freq;
    char ch;
    struct node *left, *right;
} node;

typedef struct min_heap {
    int size;
    node **arr;
} min_heap;

min_heap *create_min_heap(int capacity) {
    min_heap *heap = (min_heap *)malloc(sizeof(min_heap));
    heap->size = 0;
    heap->arr = (node **)malloc(sizeof(node *) * capacity);
    return heap;
}

void swap_nodes(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(min_heap *heap, int i) {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;
    if (left < heap->size && heap->arr[left]->freq < heap->arr[smallest]->freq)
        smallest = left;
    if (right < heap->size && heap->arr[right]->freq < heap->arr[smallest]->freq)
        smallest = right;
    if (smallest != i) {
        swap_nodes(&heap->arr[i], &heap->arr[smallest]);
        min_heapify(heap, smallest);
    }
}

node *extract_min(min_heap *heap) {
    node *temp = heap->arr[0];
    heap->arr[0] = heap->arr[heap->size - 1];
    --heap->size;
    min_heapify(heap, 0);
    return temp;
}

void insert_node(min_heap *heap, node *n) {
    ++heap->size;
    int i = heap->size - 1;
    while (i > 0 && heap->arr[(i - 1) / 2]->freq > n->freq) {
        heap->arr[i] = heap->arr[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap->arr[i] = n;
}

node *build_huffman_tree(int freq[], char ch[], int size) {
    min_heap *heap = create_min_heap(size);
    for (int i = 0; i < size; ++i) {
        node *n = (node *)malloc(sizeof(node));
        n->ch = ch[i];
        n->freq = freq[i];
        n->left = n->right = NULL;
        insert_node(heap, n);
    }
    while (heap->size > 1) {
        node *left = extract_min(heap);
        node *right = extract_min(heap);
        node *parent = (node *)malloc(sizeof(node));
        parent->freq = left->freq + right->freq;
        parent->ch = '\0';
        parent->left = left;
        parent->right = right;
        insert_node(heap, parent);
    }
    return extract_min(heap);
}

void print_codes(node *root, char code[], int top) {
    if (root->left) {
        code[top] = '0';
        print_codes(root->left, code, top + 1);
    }
    if (root->right) {
        code[top] = '1';
        print_codes(root->right, code, top + 1);
    }
    if (!root->left && !root->right) {
        printf("%c: %s\n", root->ch, code);
        return;
    }
}

void huffman_coding(int freq[], char ch[], int size) {
    node *root = build_huffman_tree(freq, ch, size);
    char code[MAX_CHAR_COUNT];
    print_codes(root, code, 0);
}

int main() {
    char str[] = "Huffman coding is a lossless data compression algorithm";
    int freq[MAX_CHAR_COUNT] = {0};
    int size = strlen(str);
    for (int i = 0; i < size; i++)
        freq[str[i]]++;
    huffman_coding(freq, str, size);
    return 0;
}