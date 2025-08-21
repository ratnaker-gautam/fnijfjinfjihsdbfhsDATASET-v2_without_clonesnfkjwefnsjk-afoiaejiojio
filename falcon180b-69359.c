//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_CODE_LEN 10

// Huffman tree node
struct node {
    int freq;
    char ch;
    struct node *left;
    struct node *right;
};

// Utility function to create a new node
struct node* newNode(int freq, char ch) {
    struct node* node = (struct node*)malloc(sizeof(struct node));
    node->freq = freq;
    node->ch = ch;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to create a Huffman code for each character
void createCode(struct node* root, char ch, char* code, int codeLen) {
    if (root == NULL)
        return;

    if (root->left == NULL && root->right == NULL) {
        code[codeLen] = '\0';
        printf("%c -> %s\n", ch, code);
        return;
    }

    createCode(root->left, ch, code, codeLen);
    createCode(root->right, ch, code, codeLen);
}

// Function to build a Huffman tree
struct node* buildTree(char text[], int freq[], int n) {
    struct node* root = NULL;
    for (int i = 0; i < n; i++) {
        struct node* left = newNode(freq[i], text[i]);
        struct node* right = NULL;
        int j = i + 1;
        while (j < n && freq[j] == freq[i]) {
            right = newNode(freq[j], text[j]);
            j++;
        }

        if (left->freq < right->freq) {
            left->right = right;
            root = left;
        }
        else {
            left->left = right;
            root = right;
        }
    }
    return root;
}

// Function to generate Huffman codes
void generateCodes(struct node* root, char code[], int codeLen) {
    if (root == NULL)
        return;

    if (root->left == NULL && root->right == NULL) {
        code[codeLen] = '\0';
        printf("%c -> %s\n", root->ch, code);
        return;
    }

    generateCodes(root->left, code, codeLen);
    generateCodes(root->right, code, codeLen);
}

// Function to compress text using Huffman codes
void compress(char text[], int freq[], int n, char code[], int codeLen) {
    int i = 0;
    while (i < n) {
        int j = 0;
        while (code[j]!= text[i])
            j++;

        printf("%c", code[j]);
        i++;
    }
}

int main() {
    char text[MAX_CODE_LEN] = "Huffman coding is a lossless data compression algorithm.";
    int freq[MAX_CODE_LEN] = {0};
    int n = strlen(text);

    // Count frequency of each character
    for (int i = 0; i < n; i++) {
        freq[text[i]]++;
    }

    // Build Huffman tree
    struct node* root = buildTree(text, freq, n);

    // Generate Huffman codes
    char code[MAX_CODE_LEN];
    generateCodes(root, code, 0);

    // Compress text using Huffman codes
    printf("Compressed text: ");
    compress(text, freq, n, code, strlen(code));

    return 0;
}