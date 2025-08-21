//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_SIZE 256

typedef struct Node {
    char character;
    struct Node* left;
    struct Node* right;
} Node;

void insertNode(Node* node, char character) {
    if (node == NULL) {
        node = (Node*)malloc(sizeof(Node));
        node->character = character;
        node->left = NULL;
        node->right = NULL;
    } else if (character < node->character) {
        insertNode(node->left, character);
    } else {
        insertNode(node->right, character);
    }
}

void huffmanEncode(Node* node, char* buffer, int index) {
    if (node != NULL) {
        buffer[index] = node->character;
        index++;

        huffmanEncode(node->left, buffer, index);
        huffmanEncode(node->right, buffer, index);
    }
}

int main() {
    char text[] = "This is a sample text for Huffman coding.";
    int textLength = strlen(text);

    Node* root = NULL;
    for (int i = 0; i < textLength; i++) {
        insertNode(root, text[i]);
    }

    char* encodedText = (char*)malloc(textLength * 2);
    int encodedTextIndex = 0;
    huffmanEncode(root, encodedText, encodedTextIndex);

    printf("Original text: %s\n", text);
    printf("Encoded text: %s\n", encodedText);

    free(encodedText);
    free(root);

    return 0;
}