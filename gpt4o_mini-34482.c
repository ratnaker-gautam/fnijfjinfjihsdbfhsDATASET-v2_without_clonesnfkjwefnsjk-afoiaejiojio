//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_CODE_SIZE 256

typedef struct Node {
    char character;
    unsigned frequency;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *nodes[MAX_CODE_SIZE];
    int size;
} MinHeap;

Node* createNode(char character, unsigned frequency) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

MinHeap* createMinHeap() {
    MinHeap* heap = (MinHeap*) malloc(sizeof(MinHeap));
    heap->size = 0;
    return heap;
}

void insertMinHeap(MinHeap* heap, Node* node) {
    heap->nodes[heap->size] = node;
    int current = heap->size++;
    while (current && heap->nodes[current]->frequency < heap->nodes[(current - 1) / 2]->frequency) {
        Node* temp = heap->nodes[current];
        heap->nodes[current] = heap->nodes[(current - 1) / 2];
        heap->nodes[(current - 1) / 2] = temp;
        current = (current - 1) / 2;
    }
}

Node* extractMin(MinHeap* heap) {
    Node* root = heap->nodes[0];
    heap->nodes[0] = heap->nodes[--heap->size];
    int current = 0;
    while (1) {
        int left = 2 * current + 1;
        int right = 2 * current + 2;
        int smallest = current;

        if (left < heap->size && heap->nodes[left]->frequency < heap->nodes[smallest]->frequency) {
            smallest = left;
        }
        if (right < heap->size && heap->nodes[right]->frequency < heap->nodes[smallest]->frequency) {
            smallest = right;
        }
        if (smallest == current) {
            break;
        }

        Node* temp = heap->nodes[current];
        heap->nodes[current] = heap->nodes[smallest];
        heap->nodes[smallest] = temp;
        current = smallest;
    }
    return root;
}

Node* buildHuffmanTree(char characters[], int frequencies[], int size) {
    MinHeap* heap = createMinHeap();
    for (int i = 0; i < size; i++) {
        insertMinHeap(heap, createNode(characters[i], frequencies[i]));
    }

    while (heap->size > 1) {
        Node* left = extractMin(heap);
        Node* right = extractMin(heap);

        Node* combined = createNode('\0', left->frequency + right->frequency);
        combined->left = left;
        combined->right = right;
        insertMinHeap(heap, combined);
    }

    Node* root = extractMin(heap);
    free(heap);
    return root;
}

void generateCodes(Node* root, char* code, int depth, char codes[MAX_CODE_SIZE][MAX_CODE_SIZE]) {
    if (root->left) {
        code[depth] = '0';
        generateCodes(root->left, code, depth + 1, codes);
    }
    if (root->right) {
        code[depth] = '1';
        generateCodes(root->right, code, depth + 1, codes);
    }
    if (!root->left && !root->right) {
        code[depth] = '\0';
        strcpy(codes[(unsigned char)root->character], code);
    }
}

void compress(const char* input) {
    int frequencies[256] = {0};
    char characters[256];
    int size = 0;

    for (int i = 0; input[i]; i++) {
        frequencies[(unsigned char)input[i]]++;
    }

    for (int i = 0; i < 256; i++) {
        if (frequencies[i]) {
            characters[size++] = (char)i;
        }
    }

    Node* root = buildHuffmanTree(characters, frequencies, size);
    char codes[MAX_CODE_SIZE][MAX_CODE_SIZE] = {0};
    char code[MAX_CODE_SIZE];
    generateCodes(root, code, 0, codes);

    printf("Huffman Codes:\n");
    for (int i = 0; i < size; i++) {
        printf("%c: %s\n", characters[i], codes[(unsigned char)characters[i]]);
    }

    free(root);
}

int main() {
    char input[MAX_INPUT_SIZE];
    printf("Enter the text to compress: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    compress(input);
    return 0;
}