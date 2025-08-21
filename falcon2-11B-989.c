//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct Node {
    int freq;
    char symbol;
    struct Node *left, *right;
} Node;

Node* newNode(char symbol, int freq) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->freq = freq;
    node->symbol = symbol;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node* insert(Node* node, char symbol, int freq) {
    if (node == NULL) {
        node = newNode(symbol, freq);
        return node;
    }
    if (node->freq > freq) {
        node->left = insert(node->left, symbol, freq);
    } else {
        node->right = insert(node->right, symbol, freq);
    }
    return node;
}

Node* merge(Node* root1, Node* root2) {
    if (root1 == NULL) return root2;
    if (root2 == NULL) return root1;

    if (root1->freq < root2->freq) {
        root1->right = merge(root1->right, root2);
    } else {
        root2->left = merge(root1, root2->left);
    }

    return root1;
}

Node* buildHuffmanTree(int* freq, int size) {
    Node* root = NULL;
    for (int i = 0; i < size; i++) {
        insert(root, freq[i], freq[i]);
    }
    root = merge(root, root);
    return root;
}

char* huffmanEncode(char* str, Node* root) {
    char* encoded = (char*)malloc(strlen(str) * sizeof(char));
    int i = 0;
    for (int j = 0; j < strlen(str); j++) {
        if (root == NULL) break;
        while (root->symbol!= str[j]) {
            root = root->right;
            if (root == NULL) break;
        }
        encoded[i++] = root->symbol;
        root = root->left;
    }
    encoded[i] = '\0';
    return encoded;
}

int main() {
    int freq[26] = {0};
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        freq[rand() % 26]++;
    }
    Node* root = buildHuffmanTree(freq, 26);
    char str[] = "This is a test string for Huffman coding";
    char* encoded = huffmanEncode(str, root);
    printf("Original string: %s\n", str);
    printf("Encoded string: %s\n", encoded);
    free(encoded);
    return 0;
}