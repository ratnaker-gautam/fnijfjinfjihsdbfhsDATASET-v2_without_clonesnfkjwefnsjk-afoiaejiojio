//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_ Nodes 1024

typedef struct Node {
    char character;
    int frequency;
    struct Node* left;
    struct Node* right;
} Node;

Node* insertNode(Node* node, char character, int frequency) {
    if (node == NULL) {
        node = malloc(sizeof(Node));
        node->character = character;
        node->frequency = frequency;
        node->left = NULL;
        node->right = NULL;
    } else if (character < node->character) {
        node->left = insertNode(node->left, character, frequency);
    } else {
        node->right = insertNode(node->right, character, frequency);
    }

    return node;
}

void huffmanCoding(Node* node) {
    printf("Character: %c, Frequency: %d, Code: ", node->character, node->frequency);
    char code[256];
    encode(node, code);
    printf("Code: %s\n", code);
}

void encode(Node* node, char* code) {
    code[0] = '\0';
    if (node->left == NULL && node->right == NULL) {
        code[0] = node->character;
    } else {
        encode(node->left, code);
        encode(node->right, code);
        int length = strlen(code);
        code[length] = node->character;
        code[length + 1] = '\0';
    }
}

int main() {
    Node* root = insertNode(NULL, 'a', 5);
    insertNode(root, 'b', 3);
    insertNode(root, 'c', 2);
    insertNode(root, 'd', 4);
    insertNode(root, 'e', 3);

    huffmanCoding(root);

    return 0;
}