//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char ch;
    int freq;
    struct node *left, *right;
} node;

typedef struct heap {
    int size;
    int capacity;
    struct node **arr;
} heap;

heap *createHeap(int capacity) {
    heap *h = (heap *)malloc(sizeof(heap));
    h->size = 0;
    h->capacity = capacity;
    h->arr = (node **)malloc(capacity * sizeof(node *));
    return h;
}

void swap(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(heap *h, int i) {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;
    if (left < h->size && h->arr[left]->freq < h->arr[smallest]->freq)
        smallest = left;
    if (right < h->size && h->arr[right]->freq < h->arr[smallest]->freq)
        smallest = right;
    if (smallest != i) {
        swap(&h->arr[i], &h->arr[smallest]);
        minHeapify(h, smallest);
    }
}

node *extractMin(heap *h) {
    node *temp = h->arr[0];
    h->arr[0] = h->arr[h->size - 1];
    h->size--;
    minHeapify(h, 0);
    return temp;
}

void insertNode(heap *h, node *n) {
    h->arr[h->size++] = n;
    int i = h->size - 1;
    while (i && n->freq < h->arr[(i - 1) / 2]->freq) {
        h->arr[i] = h->arr[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    h->arr[i] = n;
}

node *buildHuffmanTree(char *str, int n) {
    heap *h = createHeap(n);
    for (int i = 0; i < n; i++) {
        node *n = (node *)malloc(sizeof(node));
        n->ch = str[i];
        n->freq = 1;
        n->left = n->right = NULL;
        insertNode(h, n);
    }
    while (h->size > 1) {
        node *left = extractMin(h);
        node *right = extractMin(h);
        node *n = (node *)malloc(sizeof(node));
        n->ch = '\0';
        n->freq = left->freq + right->freq;
        n->left = left;
        n->right = right;
        insertNode(h, n);
    }
    return extractMin(h);
}

void printHuffmanCodes(node *root, char *code, int n) {
    if (!root)
        return;
    if (!root->left && !root->right) {
        printf("%c: %s\n", root->ch, code);
        return;
    }
    printHuffmanCodes(root->left, strcat(code, "0"), n);
    printHuffmanCodes(root->right, strcat(code, "1"), n);
}

void freeTree(node *root) {
    if (!root)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    char str[] = "Huffman coding is a lossless data compression algorithm.";
    int n = strlen(str);
    node *root = buildHuffmanTree(str, n);
    char code[n];
    code[0] = '\0';
    printHuffmanCodes(root, code, n);
    freeTree(root);
    return 0;
}