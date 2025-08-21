//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    unsigned char ch;
    unsigned int freq;
    struct Node *left, *right;
} Node;

Node *newNode(unsigned char ch, unsigned int freq) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->ch = ch;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

Node *insert(Node **root, Node *node) {
    if (*root == NULL)
        *root = node;
    else if (node->freq < (*root)->freq)
        (*root)->left = insert(&(*root)->left, node);
    else
        (*root)->right = insert(&(*root)->right, node);
    return *root;
}

void printCodesHelper(Node *root, unsigned char *code, unsigned int len, unsigned int *codeLen) {
    if (root->left) {
        code[len] = '0';
        printCodesHelper(root->left, code, len + 1, codeLen);
    }
    if (root->right) {
        code[len] = '1';
        printCodesHelper(root->right, code, len + 1, codeLen);
    }
    if (root->left == NULL && root->right == NULL) {
        code[len] = '\0';
        printf("%c: %s\n", root->ch, code);
        *codeLen += len;
    }
}

void printCodes(Node *root) {
    unsigned char code[1024];
    unsigned int len = 0, codeLen = 0;
    printCodesHelper(root, code, len, &codeLen);
    printf("Total code length: %d\n", codeLen);
}

int main() {
    char *input = "Huffman Coding is a data compression algorithm";
    unsigned int freq[256] = {0};
    Node *root = NULL;

    for (int i = 0; input[i]; i++)
        freq[input[i]]++;

    for (int i = 0; i < 256; i++) {
        if (freq[i])
            insert(&root, newNode(i, freq[i]));
    }

    printCodes(root);
    return 0;
}