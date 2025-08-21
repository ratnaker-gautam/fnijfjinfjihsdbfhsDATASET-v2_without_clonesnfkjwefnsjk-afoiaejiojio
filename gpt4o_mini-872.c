//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

typedef struct Node {
    char character;
    unsigned freq;
    struct Node *left, *right;
} Node;

Node* createNode(char character, unsigned freq) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->character = character;
    newNode->freq = freq;
    newNode->left = newNode->right = NULL;
    return newNode;
}

void swap(Node** a, Node** b) {
    Node* temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(Node** arr, int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left]->freq < arr[smallest]->freq)
        smallest = left;
    if (right < n && arr[right]->freq < arr[smallest]->freq)
        smallest = right;
    
    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        heapify(arr, n, smallest);
    }
}

Node* buildHuffmanTree(char characters[], int freq[], int size) {
    Node** minHeap = (Node**)malloc(size * sizeof(Node*));
    for (int i = 0; i < size; i++)
        minHeap[i] = createNode(characters[i], freq[i]);

    for (int i = size / 2 - 1; i >= 0; i--)
        heapify(minHeap, size, i);
    
    while (size > 1) {
        Node* left = minHeap[0];
        minHeap[0] = minHeap[size - 1];
        size--;
        heapify(minHeap, size, 0);
        
        Node* right = minHeap[0];
        minHeap[0] = createNode('\0', left->freq + right->freq);
        minHeap[0]->left = left;
        minHeap[0]->right = right;
        heapify(minHeap, size, 0);
        size++;
    }
    
    Node* root = minHeap[0];
    free(minHeap);
    return root;
}

void generateHuffmanCodes(Node* root, char* code, int top, char codes[MAX_TREE_NODES][MAX_TREE_NODES]) {
    if (root->left) {
        code[top] = '0';
        generateHuffmanCodes(root->left, code, top + 1, codes);
    }
  
    if (root->right) {
        code[top] = '1';
        generateHuffmanCodes(root->right, code, top + 1, codes);
    }
  
    if (!(root->left) && !(root->right)) {
        code[top] = '\0';
        strcpy(codes[(unsigned char)root->character], code);
    }
}

void freeTree(Node* root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main() {
    char input[1024];
    printf("Enter a string to encode using Huffman coding: ");
    fgets(input, sizeof(input), stdin);
    
    int freq[256] = {0};
    for (int i = 0; input[i]; i++)
        freq[(unsigned char)input[i]]++;

    char characters[MAX_TREE_NODES];
    int size = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i]) {
            characters[size] = (char)i;
            freq[size] = freq[i];
            size++;
        }
    }

    Node* root = buildHuffmanTree(characters, freq, size);
    char codes[MAX_TREE_NODES][MAX_TREE_NODES];
    char code[MAX_TREE_NODES];
    generateHuffmanCodes(root, code, 0, codes);

    printf("Character Huffman Codes:\n");
    for (int i = 0; i < size; i++) {
        printf("'%c' : %s\n", characters[i], codes[(unsigned char)characters[i]]);
    }

    printf("\nEncoded string: ");
    for (int i = 0; input[i]; i++) {
        if (input[i] != '\n')
            printf("%s", codes[(unsigned char)input[i]]);
    }
    printf("\n");

    freeTree(root);
    return 0;
}