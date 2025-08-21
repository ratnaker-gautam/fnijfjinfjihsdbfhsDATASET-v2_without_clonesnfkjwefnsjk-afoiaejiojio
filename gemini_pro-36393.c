//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct node {
    char data;
    int freq;
    struct node *left;
    struct node *right;
} node;

typedef struct min_heap {
    node** arr;
    int size;
    int capacity;
} min_heap;

min_heap* create_min_heap(int capacity) {
    min_heap* heap = (min_heap*)malloc(sizeof(min_heap));
    heap->arr = (node**)malloc(capacity * sizeof(node*));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void swap(node** a, node** b) {
    node* temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(min_heap* heap, int i) {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;

    if (left < heap->size && heap->arr[left]->freq < heap->arr[smallest]->freq) {
        smallest = left;
    }

    if (right < heap->size && heap->arr[right]->freq < heap->arr[smallest]->freq) {
        smallest = right;
    }

    if (smallest != i) {
        swap(&heap->arr[i], &heap->arr[smallest]);
        min_heapify(heap, smallest);
    }
}

node* extract_min(min_heap* heap) {
    if (heap->size == 0) {
        return NULL;
    }

    node* min = heap->arr[0];
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size--;
    min_heapify(heap, 0);

    return min;
}

void insert_min_heap(min_heap* heap, node* n) {
    if (heap->size == heap->capacity) {
        return;
    }

    heap->arr[heap->size] = n;
    heap->size++;

    int i = heap->size - 1;
    while (i > 0 && heap->arr[i]->freq < heap->arr[(i - 1) / 2]->freq) {
        swap(&heap->arr[i], &heap->arr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void build_min_heap(min_heap* heap) {
    for (int i = heap->size / 2 - 1; i >= 0; i--) {
        min_heapify(heap, i);
    }
}

node* create_node(char data, int freq) {
    node* n = (node*)malloc(sizeof(node));
    n->data = data;
    n->freq = freq;
    n->left = NULL;
    n->right = NULL;
    return n;
}

node* build_huffman_tree(char* str, int len) {
    int freq[MAX_SIZE] = {0};
    for (int i = 0; i < len; i++) {
        freq[str[i]]++;
    }

    min_heap* heap = create_min_heap(len);
    for (int i = 0; i < MAX_SIZE; i++) {
        if (freq[i] > 0) {
            insert_min_heap(heap, create_node(i, freq[i]));
        }
    }

    build_min_heap(heap);

    while (heap->size > 1) {
        node* left = extract_min(heap);
        node* right = extract_min(heap);

        node* parent = create_node('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;

        insert_min_heap(heap, parent);
    }

    return extract_min(heap);
}

void print_huffman_codes(node* root, char* code, int len) {
    if (root == NULL) {
        return;
    }

    if (root->data != '\0') {
        printf("%c: %s\n", root->data, code);
        return;
    }

    print_huffman_codes(root->left, strcat(code, "0"), len + 1);
    print_huffman_codes(root->right, strcat(code, "1"), len + 1);
}

void huffman_coding(char* str, int len) {
    node* root = build_huffman_tree(str, len);
    print_huffman_codes(root, "", 0);
}

int main() {
    char str[] = "HuffmanCoding";
    int len = strlen(str);

    huffman_coding(str, len);

    return 0;
}