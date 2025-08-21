//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: sophisticated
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

Node* insert(Node* node, char character, int frequency) {
    if (node == NULL) {
        node = (Node*)malloc(sizeof(Node));
        node->character = character;
        node->frequency = frequency;
        node->left = NULL;
        node->right = NULL;
    } else if (character < node->character) {
        node->left = insert(node->left, character, frequency);
    } else {
        node->right = insert(node->right, character, frequency);
    }
    return node;
}

void huffman_encode(Node* node, char* buffer, int index) {
    if (node) {
        huffman_encode(node->left, buffer, index);
        huffman_encode(node->right, buffer, index);

        char code[4] = "";
        int i = 0;
        if (node->left) {
            code[i++] = '0';
        }
        if (node->right) {
            code[i++] = '1';
        }
        code[i] = '\0';

        buffer[index] = node->character;
        buffer[index+1] = code[0];
        buffer[index+2] = code[1];
        buffer[index+3] = code[2];

        index += 3;
    }
}

int main() {
    char text[] = "This is a sample text for huffman coding.";
    int text_length = strlen(text);

    Node* root = NULL;
    for (int i = 0; i < text_length; i++) {
        insert(root, text[i], 1);
    }

    char buffer[text_length * 4];
    int index = 0;
    huffman_encode(root, buffer, index);

    printf("%s", buffer);

    return 0;
}