//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: intelligent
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
        node = (struct Node*)malloc(sizeof(struct Node));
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

void huffmanEncode(Node* node, char* buffer) {
    if (node) {
        buffer[0] = '\0';
        huffmanEncode(node->left, buffer);
        huffmanEncode(node->right, buffer);
        sprintf(buffer, "%c%s", node->character, buffer);
    }
}

int main() {
    char text[] = "This is a sample text for huffman coding";
    int frequency[256] = {0};
    Node* root = NULL;
    char encodedText[1024] = "";

    // Calculate character frequencies
    for (int i = 0; i < strlen(text); i++) {
        frequency[text[i]]++;
    }

    // Construct the Huffman tree
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            root = insertNode(root, (char)i, frequency[i]);
        }
    }

    // Encode the text
    huffmanEncode(root, encodedText);

    // Print the encoded text
    printf("%s", encodedText);

    return 0;
}