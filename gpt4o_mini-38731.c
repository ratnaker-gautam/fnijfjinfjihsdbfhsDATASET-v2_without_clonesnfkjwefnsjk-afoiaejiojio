//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

typedef struct Node {
    char character;
    unsigned frequency;
    struct Node *left, *right;
} Node;

Node* createNode(char character, unsigned frequency) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

int compareNodes(const void* a, const void* b) {
    return ((Node*)a)->frequency - ((Node*)b)->frequency;
}

Node* buildHuffmanTree(char* data, unsigned* freq, int size) {
    Node* nodes[MAX_TREE_NODES];
    for (int i = 0; i < size; i++) {
        nodes[i] = createNode(data[i], freq[i]);
    }

    while (size > 1) {
        qsort(nodes, size, sizeof(Node*), compareNodes);

        Node* left = nodes[0];
        Node* right = nodes[1];

        Node* newNode = createNode('\0', left->frequency + right->frequency);
        newNode->left = left;
        newNode->right = right;

        nodes[1] = newNode;
        size--;
    }

    return nodes[0];
}

void generateCodes(Node* root, char* code, int top, char codes[MAX_TREE_NODES][MAX_TREE_NODES]) {
    if (root->left) {
        code[top] = '0';
        generateCodes(root->left, code, top + 1, codes);
    }

    if (root->right) {
        code[top] = '1';
        generateCodes(root->right, code, top + 1, codes);
    }

    if (!(root->left) && !(root->right)) {
        code[top] = '\0';
        strcpy(codes[(unsigned char)root->character], code);
    }
}

void printCodes(char codes[MAX_TREE_NODES][MAX_TREE_NODES], char* data, int size) {
    printf("Huffman Codes:\n");
    for (int i = 0; i < size; i++) {
        printf("%c: %s\n", data[i], codes[(unsigned char)data[i]]);
    }
}

int main() {
    char data[] = "huffman coding in c";
    int freq[MAX_TREE_NODES] = {0};

    // Calculate frequency of each character
    for (int i = 0; i < strlen(data); i++) {
        freq[(unsigned char)data[i]]++;
    }

    char uniqueChars[MAX_TREE_NODES];
    unsigned uniqueFreq[MAX_TREE_NODES];
    int uniqueCount = 0;

    for (int i = 0; i < MAX_TREE_NODES; i++) {
        if (freq[i] > 0) {
            uniqueChars[uniqueCount] = (char)i;
            uniqueFreq[uniqueCount] = freq[i];
            uniqueCount++;
        }
    }

    Node* root = buildHuffmanTree(uniqueChars, uniqueFreq, uniqueCount);

    char codes[MAX_TREE_NODES][MAX_TREE_NODES];
    char code[MAX_TREE_NODES];
    
    generateCodes(root, code, 0, codes);
    printCodes(codes, uniqueChars, uniqueCount);

    // Free the Huffman tree (Memory cleanup)
    // Normally we should implement a function to free all nodes
    // However, this is omitted for brevity

    return 0;
}