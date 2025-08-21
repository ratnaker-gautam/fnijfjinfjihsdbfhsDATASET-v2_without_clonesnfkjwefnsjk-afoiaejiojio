//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char ch;
    int freq;
    struct node *left, *right;
};

struct minHeap {
    struct node **arr;
    int size;
    int capacity;
};

struct minHeap *createMinHeap(int capacity) {
    struct minHeap *minHeap = (struct minHeap *)malloc(sizeof(struct minHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->arr = (struct node **)malloc(capacity * sizeof(struct node *));
    return minHeap;
}

void swapNodes(struct node **a, struct node **b) {
    struct node *temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(struct minHeap *minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->arr[left]->freq < minHeap->arr[smallest]->freq) {
        smallest = left;
    }

    if (right < minHeap->size && minHeap->arr[right]->freq < minHeap->arr[smallest]->freq) {
        smallest = right;
    }

    if (smallest != idx) {
        swapNodes(&minHeap->arr[smallest], &minHeap->arr[idx]);
        minHeapify(minHeap, smallest);
    }
}

struct node *extractMin(struct minHeap *minHeap) {
    struct node *temp = minHeap->arr[0];
    minHeap->arr[0] = minHeap->arr[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

void insertNode(struct minHeap *minHeap, struct node *node) {
    ++minHeap->size;
    int i = minHeap->size - 1;

    while (i && node->freq < minHeap->arr[(i - 1) / 2]->freq) {
        minHeap->arr[i] = minHeap->arr[(i - 1) / 2];
        i = (i - 1) / 2;
    }

    minHeap->arr[i] = node;
}

void buildMinHeap(struct minHeap *minHeap) {
    int n = minHeap->size;
    for (int i = (n - 1) / 2; i >= 0; --i) {
        minHeapify(minHeap, i);
    }
}

struct node *huffmanTree(char *text, int size) {
    struct minHeap *minHeap = createMinHeap(size);

    for (int i = 0; i < size; ++i) {
        struct node *node = (struct node *)malloc(sizeof(struct node));
        node->ch = text[i];
        node->freq = 1;
        node->left = node->right = NULL;
        insertNode(minHeap, node);
    }

    buildMinHeap(minHeap);

    while (minHeap->size != 1) {
        struct node *left = extractMin(minHeap);
        struct node *right = extractMin(minHeap);

        struct node *parent = (struct node *)malloc(sizeof(struct node));
        parent->ch = '\0';
        parent->freq = left->freq + right->freq;
        parent->left = left;
        parent->right = right;

        insertNode(minHeap, parent);
    }

    return extractMin(minHeap);
}

void printCodes(struct node *root, char *code, int top) {
    if (root->left) {
        code[top] = '0';
        printCodes(root->left, code, top + 1);
    }

    if (root->right) {
        code[top] = '1';
        printCodes(root->right, code, top + 1);
    }

    if (!root->left && !root->right) {
        printf("%c: %s\n", root->ch, code);
        return;
    }
}

void huffmanEncoding(char *text, int size) {
    struct node *root = huffmanTree(text, size);

    char code[size];
    printCodes(root, code, 0);
}

int main() {
    char text[] = "This is a test string for huffman coding.";

    int size = strlen(text);

    printf("Text: %s\n", text);

    huffmanEncoding(text, size);

    return 0;
}