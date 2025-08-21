//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: minimalist
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct node {
    unsigned char character;
    int freq;
    struct node *left, *right;
} node;

typedef struct priority_queue {
    node *heap[256];
    int size;
} priority_queue;

void init_priority_queue(priority_queue *pq) {
    pq->size = 0;
}

void swap(node **a, node **b) {
    node *temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(priority_queue *pq, int i) {
    int smallest = i;
    if (2 * i + 1 < pq->size && pq->heap[2 * i + 1]->freq < pq->heap[smallest]->freq)
        smallest = 2 * i + 1;
    if (2 * i + 2 < pq->size && pq->heap[2 * i + 2]->freq < pq->heap[smallest]->freq)
        smallest = 2 * i + 2;
    if (smallest != i) {
        swap(&pq->heap[i], &pq->heap[smallest]);
        heapify(pq, smallest);
    }
}

void insert(priority_queue *pq, node *n) {
    pq->heap[pq->size++] = n;
    for (int i = pq->size / 2 - 1; i >= 0; i--)
        heapify(pq, i);
}

node *extract_min(priority_queue *pq) {
    node *min = pq->heap[0];
    pq->heap[0] = pq->heap[--pq->size];
    heapify(pq, 0);
    return min;
}

node *build_huffman_tree(unsigned char *str, int len) {
    priority_queue pq;
    init_priority_queue(&pq);
    for (int i = 0; i < len; i++) {
        node *n = malloc(sizeof(*n));
        n->character = str[i];
        n->freq = 1;
        n->left = n->right = NULL;
        insert(&pq, n);
    }
    while (pq.size > 1) {
        node *left = extract_min(&pq);
        node *right = extract_min(&pq);
        node *parent = malloc(sizeof(*parent));
        parent->character = '\0';
        parent->freq = left->freq + right->freq;
        parent->left = left;
        parent->right = right;
        insert(&pq, parent);
    }
    return extract_min(&pq);
}

void print_codes(node *root, unsigned char *code, int top) {
    if (root->left) {
        code[top] = 0;
        print_codes(root->left, code, top + 1);
    }
    if (root->right) {
        code[top] = 1;
        print_codes(root->right, code, top + 1);
    }
    if (!root->left && !root->right) {
        printf("%c: ", root->character);
        for (int i = 0; i < top; i++)
            printf("%d", code[i]);
        printf("\n");
    }
}

void huffman_codes(unsigned char *str, int len) {
    node *root = build_huffman_tree(str, len);
    unsigned char code[256];
    print_codes(root, code, 0);
}

int main() {
    unsigned char str[] = "Huffman coding is a lossless data compression algorithm.";
    int len = strlen(str);
    huffman_codes(str, len);
    return 0;
}