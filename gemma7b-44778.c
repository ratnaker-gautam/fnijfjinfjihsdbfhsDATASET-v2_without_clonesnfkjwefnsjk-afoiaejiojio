//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_ Nodes 1024

typedef struct Node {
    struct Node* left;
    struct Node* right;
    char character;
    int frequency;
} Node;

void insertNode(Node* node, char character, int frequency) {
    if (node == NULL) {
        node = (Node*)malloc(sizeof(Node));
        node->left = NULL;
        node->right = NULL;
        node->character = character;
        node->frequency = frequency;
    } else if (frequency < node->frequency) {
        insertNode(node->left, character, frequency);
    } else {
        insertNode(node->right, character, frequency);
    }
}

void traverseTree(Node* node) {
    if (node) {
        printf("%c (%d) ", node->character, node->frequency);
        traverseTree(node->left);
        traverseTree(node->right);
    }
}

int main() {
    Node* root = NULL;
    char text[] = "This is a sample text for Huffman Coding.";
    int i = 0;
    int frequency[256] = {0};

    for (i = 0; text[i] != '\0'; i++) {
        frequency[text[i]]++;
    }

    for (i = 0; frequency[i] != 0; i++) {
        insertNode(root, (char)i, frequency[i]);
    }

    traverseTree(root);

    return 0;
}