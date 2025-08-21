//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR_COUNT 256

typedef struct node {
    char ch;
    int freq;
    struct node *left;
    struct node *right;
} node;

typedef struct min_heap {
    node **arr;
    int size;
    int capacity;
} min_heap;

min_heap *create_min_heap(int capacity) {
    min_heap *heap = (min_heap *)malloc(sizeof(min_heap));
    heap->arr = (node **)malloc(sizeof(node *) * capacity);
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void swap_nodes(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(min_heap *heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size && heap->arr[left]->freq < heap->arr[smallest]->freq) {
        smallest = left;
    }

    if (right < heap->size && heap->arr[right]->freq < heap->arr[smallest]->freq) {
        smallest = right;
    }

    if (smallest != idx) {
        swap_nodes(&heap->arr[smallest], &heap->arr[idx]);
        min_heapify(heap, smallest);
    }
}

void insert_node(min_heap *heap, node *new_node) {
    heap->size++;
    int i = heap->size - 1;

    while (i && new_node->freq < heap->arr[(i - 1) / 2]->freq) {
        heap->arr[i] = heap->arr[(i - 1) / 2];
        i = (i - 1) / 2;
    }

    heap->arr[i] = new_node;
}

node *extract_min(min_heap *heap) {
    if (heap->size == 1) {
        heap->size--;
        return heap->arr[0];
    }

    node *root = heap->arr[0];
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size--;
    min_heapify(heap, 0);
    return root;
}

void build_min_heap(min_heap *heap) {
    int n = heap->size;
    for (int i = (n - 1) / 2; i >= 0; i--) {
        min_heapify(heap, i);
    }
}

void print_codes(node *root, char *code, int top) {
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
    }
}

void huffman_codes(char *text) {
    int char_count[MAX_CHAR_COUNT] = {0};
    int n = strlen(text);

    for (int i = 0; i < n; i++) {
        char_count[text[i]]++;
    }

    min_heap *heap = create_min_heap(MAX_CHAR_COUNT);

    for (char c = 0; c < MAX_CHAR_COUNT; c++) {
        if (char_count[c] > 0) {
            node *new_node = (node *)malloc(sizeof(node));
            new_node->ch = c;
            new_node->freq = char_count[c];
            new_node->left = new_node->right = NULL;
            insert_node(heap, new_node);
        }
    }

    build_min_heap(heap);

    while (heap->size > 1) {
        node *left = extract_min(heap);
        node *right = extract_min(heap);

        node *new_node = (node *)malloc(sizeof(node));
        new_node->ch = '\0';
        new_node->freq = left->freq + right->freq;
        new_node->left = left;
        new_node->right = right;

        insert_node(heap, new_node);
    }

    node *root = extract_min(heap);

    char code[MAX_CHAR_COUNT];
    print_codes(root, code, 0);
}

int main() {
    char text[] = "Huffman coding is a lossless data compression algorithm.";

    printf("Original text: %s\n", text);

    huffman_codes(text);

    return 0;
}