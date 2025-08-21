//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

typedef struct HuffmanNode {
    unsigned char character;
    int frequency;
    struct HuffmanNode* left;
    struct HuffmanNode* right;
} HuffmanNode;

typedef struct {
    HuffmanNode* nodes[MAX_TREE_NODES];
    int size;
} MinHeap;

void initMinHeap(MinHeap* heap) {
    heap->size = 0;
}

void swap(HuffmanNode** a, HuffmanNode** b) {
    HuffmanNode* temp = *a;
    *a = *b;
    *b = temp;
}

void insertMinHeap(MinHeap* heap, HuffmanNode* node) {
    heap->nodes[heap->size++] = node;
    int i = heap->size - 1;

    while (i && heap->nodes[i]->frequency < heap->nodes[(i - 1) / 2]->frequency) {
        swap(&heap->nodes[i], &heap->nodes[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

HuffmanNode* removeMin(MinHeap* heap) {
    if (heap->size == 0) return NULL;

    HuffmanNode* root = heap->nodes[0];
    heap->nodes[0] = heap->nodes[--heap->size];

    int i = 0;
    while (i * 2 + 1 < heap->size) {
        int smallerChild = (i * 2 + 1);
        if (smallerChild + 1 < heap->size &&
            heap->nodes[smallerChild + 1]->frequency < heap->nodes[smallerChild]->frequency)
            smallerChild++;
        
        if (heap->nodes[i]->frequency <= heap->nodes[smallerChild]->frequency)
            break;

        swap(&heap->nodes[i], &heap->nodes[smallerChild]);
        i = smallerChild;
    }

    return root;
}

HuffmanNode* createNode(unsigned char character, int frequency) {
    HuffmanNode* node = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    node->character = character;
    node->frequency = frequency;
    node->left = node->right = NULL;
    return node;
}

HuffmanNode* buildHuffmanTree(int freq[]) {
    MinHeap heap;
    initMinHeap(&heap);

    for (int i = 0; i < MAX_TREE_NODES; ++i) {
        if (freq[i]) {
            insertMinHeap(&heap, createNode(i, freq[i]));
        }
    }

    while (heap.size > 1) {
        HuffmanNode* left = removeMin(&heap);
        HuffmanNode* right = removeMin(&heap);

        HuffmanNode* merged = createNode('\0', left->frequency + right->frequency);
        merged->left = left;
        merged->right = right;

        insertMinHeap(&heap, merged);
    }

    return removeMin(&heap);
}

void printHuffmanCodes(HuffmanNode* root, int* code, int codeLength) {
    if (root->left) {
        code[codeLength] = 0;
        printHuffmanCodes(root->left, code, codeLength + 1);
    }
    if (root->right) {
        code[codeLength] = 1;
        printHuffmanCodes(root->right, code, codeLength + 1);
    }
    if (!root->left && !root->right) {
        printf("%c: ", root->character);
        for (int i = 0; i < codeLength; i++)
            printf("%d", code[i]);
        printf("\n");
    }
}

void freeHuffmanTree(HuffmanNode* root) {
    if (!root) return;
    freeHuffmanTree(root->left);
    freeHuffmanTree(root->right);
    free(root);
}

void calculateFrequency(const char* text, int freq[]) {
    for (int i = 0; i < MAX_TREE_NODES; i++) {
        freq[i] = 0;
    }
    for (int i = 0; text[i]; i++) {
        freq[(unsigned char)text[i]]++;
    }
}

int main() {
    const char* text = "hello huffman coding";
    int freq[MAX_TREE_NODES];

    calculateFrequency(text, freq);
    
    HuffmanNode* root = buildHuffmanTree(freq);
    
    int code[MAX_TREE_NODES];
    printf("Huffman Codes:\n");
    printHuffmanCodes(root, code, 0);
    
    freeHuffmanTree(root);
    return 0;
}