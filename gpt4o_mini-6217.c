//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256
#define MAX_CODE_LENGTH 256

typedef struct Node {
    char data;
    int freq;
    struct Node *left, *right;
} Node;

typedef struct {
    Node *nodes[MAX_TREE_NODES];
    int size;
} MinHeap;

Node* createNode(char data, int freq) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->freq = freq;
    newNode->left = newNode->right = NULL;
    return newNode;
}

MinHeap* createMinHeap() {
    MinHeap *minHeap = (MinHeap *)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    return minHeap;
}

void insertMinHeap(MinHeap *minHeap, Node *node) {
    int i = minHeap->size++;
    while (i && node->freq < minHeap->nodes[(i - 1) / 2]->freq) {
        minHeap->nodes[i] = minHeap->nodes[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->nodes[i] = node;
}

Node* extractMin(MinHeap *minHeap) {
    Node *temp = minHeap->nodes[0];
    minHeap->nodes[0] = minHeap->nodes[--minHeap->size];
    int i = 0, smallest = 0, left, right;
    
    while (1) {
        left = 2 * i + 1;
        right = 2 * i + 2;
        if (left < minHeap->size && minHeap->nodes[left]->freq < minHeap->nodes[smallest]->freq)
            smallest = left;
        if (right < minHeap->size && minHeap->nodes[right]->freq < minHeap->nodes[smallest]->freq)
            smallest = right;
        if (smallest == i)
            break;
        Node *tempNode = minHeap->nodes[i];
        minHeap->nodes[i] = minHeap->nodes[smallest];
        minHeap->nodes[smallest] = tempNode;
        i = smallest;
    }
    
    return temp;
}

void buildHuffmanTree(MinHeap *minHeap) {
    while (minHeap->size != 1) {
        Node *left = extractMin(minHeap);
        Node *right = extractMin(minHeap);
        Node *top = createNode('\0', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertMinHeap(minHeap, top);
    }
}

void generateCodes(Node *root, char *code, int depth, char codes[MAX_TREE_NODES][MAX_CODE_LENGTH]) {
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
        strcpy(codes[(unsigned char)root->data], code);
    }
}

void encode(const char *input, char *encoded, char codes[MAX_TREE_NODES][MAX_CODE_LENGTH]) {
    encoded[0] = '\0';
    for (int i = 0; input[i]; i++) {
        strcat(encoded, codes[(unsigned char)input[i]]);
    }
}

void decode(Node *root, char *encoded, char *decoded) {
    Node *current = root;
    int pos = 0;
    
    for (int i = 0; encoded[i]; i++) {
        current = encoded[i] == '0' ? current->left : current->right;
        
        if (!current->left && !current->right) {
            decoded[pos++] = current->data;
            current = root;
        }
    }
    decoded[pos] = '\0';
}

void printFrequencies(const char *input, int freq[MAX_TREE_NODES]) {
    for (int i = 0; input[i]; i++) {
        freq[(unsigned char)input[i]]++;
    }
}

void freeTree(Node *root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main() {
    const char *input = "huffman coding in C programming. Let's encode this string!";
    
    // Frequency array
    int freq[MAX_TREE_NODES] = {0};
    printFrequencies(input, freq);
    
    MinHeap *minHeap = createMinHeap();
    
    for (char i = 0; i < MAX_TREE_NODES; i++) {
        if (freq[i]) {
            insertMinHeap(minHeap, createNode(i, freq[i]));
        }
    }
    
    buildHuffmanTree(minHeap);
    
    char codes[MAX_TREE_NODES][MAX_CODE_LENGTH] = {0};
    char code[MAX_CODE_LENGTH];
    generateCodes(minHeap->nodes[0], code, 0, codes);
    
    char encoded[1024] = {0};
    encode(input, encoded, codes);
    
    printf("Encoded: %s\n", encoded);
    
    char decoded[1024];
    decode(minHeap->nodes[0], encoded, decoded);
    
    printf("Decoded: %s\n", decoded);
    
    freeTree(minHeap->nodes[0]);
    free(minHeap);
    
    return 0;
}