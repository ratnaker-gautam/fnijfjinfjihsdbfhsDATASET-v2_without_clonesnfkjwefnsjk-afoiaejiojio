//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TREE_NODES 256

typedef struct HuffmanNode {
    char data;
    unsigned frequency;
    struct HuffmanNode *left, *right;
} HuffmanNode;

typedef struct {
    HuffmanNode **nodes;
    size_t size;
} MinHeap;

// Function prototypes
HuffmanNode* createNode(char data, unsigned frequency);
MinHeap* createMinHeap(size_t capacity);
void insertMinHeap(MinHeap *minHeap, HuffmanNode *node);
HuffmanNode* extractMin(MinHeap *minHeap);
void buildMinHeap(MinHeap *minHeap);
void buildHuffmanTree(const char *data, const unsigned *frequency, size_t size);
void printCodes(HuffmanNode *root, int arr[], int top);
void freeTree(HuffmanNode *node);
void compress(const char *input);
void decompress(const char *input, const char *codes[], size_t code_size);

int main() {
    const char text[] = "huffman coding example";
    printf("Original text: %s\n", text);
    compress(text);
    return 0;
}

HuffmanNode* createNode(char data, unsigned frequency) {
    HuffmanNode *node = (HuffmanNode *)malloc(sizeof(HuffmanNode));
    node->data = data;
    node->frequency = frequency;
    node->left = node->right = NULL;
    return node;
}

MinHeap* createMinHeap(size_t capacity) {
    MinHeap *minHeap = (MinHeap *)malloc(sizeof(MinHeap));
    minHeap->nodes = (HuffmanNode **)malloc(capacity * sizeof(HuffmanNode *));
    minHeap->size = 0;
    return minHeap;
}

void insertMinHeap(MinHeap *minHeap, HuffmanNode *node) {
    minHeap->nodes[minHeap->size++] = node;
    size_t i = minHeap->size - 1;

    while (i && minHeap->nodes[i]->frequency < minHeap->nodes[(i - 1) / 2]->frequency) {
        HuffmanNode *temp = minHeap->nodes[i];
        minHeap->nodes[i] = minHeap->nodes[(i - 1) / 2];
        minHeap->nodes[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }
}

HuffmanNode* extractMin(MinHeap *minHeap) {
    if (minHeap->size == 0) return NULL;
    HuffmanNode *root = minHeap->nodes[0];
    minHeap->nodes[0] = minHeap->nodes[--minHeap->size];
    buildMinHeap(minHeap);
    return root;
}

void buildMinHeap(MinHeap *minHeap) {
    for (int i = (minHeap->size / 2) - 1; i >= 0; i--) {
        size_t idx = i;
        size_t smallest = idx;
        while (true) {
            if (2 * idx + 1 < minHeap->size && minHeap->nodes[2 * idx + 1]->frequency < minHeap->nodes[smallest]->frequency) {
                smallest = 2 * idx + 1;
            }
            if (2 * idx + 2 < minHeap->size && minHeap->nodes[2 * idx + 2]->frequency < minHeap->nodes[smallest]->frequency) {
                smallest = 2 * idx + 2;
            }
            if (smallest == idx) break;
            HuffmanNode *temp = minHeap->nodes[idx];
            minHeap->nodes[idx] = minHeap->nodes[smallest];
            minHeap->nodes[smallest] = temp;
            idx = smallest;
        }
    }
}

void buildHuffmanTree(const char *data, const unsigned *frequency, size_t size) {
    MinHeap *minHeap = createMinHeap(size);

    for (size_t i = 0; i < size; ++i) {
        insertMinHeap(minHeap, createNode(data[i], frequency[i]));
    }

    while (minHeap->size > 1) {
        HuffmanNode *left = extractMin(minHeap);
        HuffmanNode *right = extractMin(minHeap);

        HuffmanNode *top = createNode('$', left->frequency + right->frequency);
        top->left = left;
        top->right = right;

        insertMinHeap(minHeap, top);
    }

    printCodes(minHeap->nodes[0], NULL, 0);
    free(minHeap->nodes);
    free(minHeap);
}

void printCodes(HuffmanNode *root, int arr[], int top) {
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1);
    }

    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1);
    }

    if (!(root->left) && !(root->right)) {
        printf("%c: ", root->data);
        for (int i = 0; i < top; ++i) {
            printf("%d", arr[i]);
        }
        printf("\n");
    }
}

void freeTree(HuffmanNode *node) {
    if (node) {
        freeTree(node->left);
        freeTree(node->right);
        free(node);
    }
}

void compress(const char *input) {
    unsigned frequency[MAX_TREE_NODES] = {0};
    size_t n = strlen(input);
    
    for (size_t i = 0; i < n; i++) {
        frequency[(unsigned char)input[i]]++;
    }

    char uniqueChars[MAX_TREE_NODES];
    size_t uniqueCount = 0;

    for (size_t i = 0; i < MAX_TREE_NODES; i++) {
        if (frequency[i] > 0) {
            uniqueChars[uniqueCount++] = (char)i;
        }
    }

    buildHuffmanTree(uniqueChars, frequency, uniqueCount);
}