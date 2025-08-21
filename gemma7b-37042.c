//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_SIZE 256

typedef struct Node {
    char character;
    int frequency;
    struct Node* left;
    struct Node* right;
} Node;

Node* insertNode(Node* node, char character, int frequency) {
    if (node == NULL) {
        node = (Node*)malloc(sizeof(Node));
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

void huffmanEncode(Node* node, char* buffer, int index) {
    if (node) {
        buffer[index] = node->character;
        index++;

        huffmanEncode(node->left, buffer, index);
        huffmanEncode(node->right, buffer, index);
    }
}

int main() {
    char text[] = "This is a sample text for Huffman Coding.";
    int textLength = strlen(text);

    Node* root = insertNode(NULL, text[0], 1);

    for (int i = 1; i < textLength; i++) {
        insertNode(root, text[i], 1);
    }

    char* encodedText = (char*)malloc(textLength * 2);
    int encodedIndex = 0;

    huffmanEncode(root, encodedText, encodedIndex);

    printf("%s", encodedText);

    free(encodedText);
    free(root);

    return 0;
}