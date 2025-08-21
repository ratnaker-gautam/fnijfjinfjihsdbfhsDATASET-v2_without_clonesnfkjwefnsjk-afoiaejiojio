//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256
#define MAX_STRING_LENGTH 1024

typedef struct TreeNode {
    char character;
    int frequency;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode* createNode(char character, int frequency) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

void swap(TreeNode** a, TreeNode** b) {
    TreeNode* temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(TreeNode* heap[], int size, int index) {
    int smallest = index;
    if (2 * index + 1 < size && heap[2 * index + 1]->frequency < heap[smallest]->frequency)
        smallest = 2 * index + 1;
    if (2 * index + 2 < size && heap[2 * index + 2]->frequency < heap[smallest]->frequency)
        smallest = 2 * index + 2;
    if (smallest != index) {
        swap(&heap[index], &heap[smallest]);
        heapify(heap, size, smallest);
    }
}

TreeNode* extractMin(TreeNode* heap[], int* size) {
    TreeNode* minNode = heap[0];
    heap[0] = heap[--(*size)];
    heapify(heap, *size, 0);
    return minNode;
}

void insertHeap(TreeNode* heap[], TreeNode* node, int* size) {
    heap[(*size)++] = node;
    for (int i = (*size) / 2 - 1; i >= 0; i--) {
        heapify(heap, *size, i);
    }
}

TreeNode* buildHuffmanTree(char characters[], int frequencies[], int size) {
    TreeNode* heap[MAX_TREE_NODES];
    int heapSize = 0;

    for (int i = 0; i < size; i++) {
        insertHeap(heap, createNode(characters[i], frequencies[i]), &heapSize);
    }

    while (heapSize > 1) {
        TreeNode* left = extractMin(heap, &heapSize);
        TreeNode* right = extractMin(heap, &heapSize);
        TreeNode* newNode = createNode('\0', left->frequency + right->frequency);
        newNode->left = left;
        newNode->right = right;
        insertHeap(heap, newNode, &heapSize);
    }

    return extractMin(heap, &heapSize);
}

void generateCodes(TreeNode* root, char codes[][MAX_TREE_NODES], char* currentCode, int depth) {
    if (!root) return;

    if (root->left == NULL && root->right == NULL) {
        strcpy(codes[(unsigned char)root->character], currentCode);
    }

    currentCode[depth] = '0';
    generateCodes(root->left, codes, currentCode, depth + 1);
    
    currentCode[depth] = '1';
    generateCodes(root->right, codes, currentCode, depth + 1);
}

void printHuffmanCodes(char characters[], char codes[][MAX_TREE_NODES], int size) {
    printf("Huffman Codes:\n");
    for (int i = 0; i < size; i++) {
        printf("Character: '%c', Code: %s\n", characters[i], codes[(unsigned char)characters[i]]);
    }
}

void encodeString(const char* input, char* output, char codes[][MAX_TREE_NODES]) {
    output[0] = '\0';
    for (int i = 0; input[i]; i++) {
        strcat(output, codes[(unsigned char)input[i]]);
    }
}

int main() {
    char input[MAX_STRING_LENGTH];
    printf("Welcome to the Enchanted Huffman Coding Realm!\n");
    printf("Please enter a string (up to 1024 characters): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    int frequencies[MAX_TREE_NODES] = {0};
    char characters[MAX_TREE_NODES];
    int uniqueChars = 0;

    // Count character frequencies
    for (int i = 0; input[i]; i++) {
        unsigned char charIndex = (unsigned char)input[i];
        if (frequencies[charIndex] == 0) {
            characters[uniqueChars++] = input[i];
        }
        frequencies[charIndex]++;
    }

    TreeNode* root = buildHuffmanTree(characters, frequencies, uniqueChars);
    char codes[MAX_TREE_NODES][MAX_TREE_NODES] = {0};
    char currentCode[MAX_TREE_NODES];
    
    generateCodes(root, codes, currentCode, 0);
    printHuffmanCodes(characters, codes, uniqueChars);

    char encodedOutput[MAX_STRING_LENGTH * 8] = {0};
    encodeString(input, encodedOutput, codes);
    
    printf("Encoded output: %s\n", encodedOutput);
    
    // Memory cleanup here if needed
    free(root); // Just for example, better implementation needed for node deletions!

    return 0;
}