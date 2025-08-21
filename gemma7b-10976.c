//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_ Nodes 1000

typedef struct Node {
    char character;
    int frequency;
    struct Node* left;
    struct Node* right;
} Node;

void huffman_encode(Node* root, char* encoded_string) {
    if (root == NULL) {
        return;
    }
    huffman_encode(root->left, encoded_string);
    huffman_encode(root->right, encoded_string);
    encoded_string[root->character] = root->frequency;
}

int main() {
    char text[] = "ABACAABCAAAAA";
    int text_length = strlen(text);
    Node* root = NULL;
    char* encoded_string = malloc(text_length);

    for (int i = 0; i < text_length; i++) {
        Node* node = malloc(sizeof(Node));
        node->character = text[i];
        node->frequency = 1;
        node->left = NULL;
        node->right = NULL;

        if (root == NULL) {
            root = node;
        } else {
            Node* current = root;
            Node* previous = NULL;
            while (current) {
                if (node->character < current->character) {
                    previous = current;
                    current = current->left;
                } else {
                    previous = current;
                    current = current->right;
                }
            }
            previous->right = node;
        }
    }

    huffman_encode(root, encoded_string);

    for (int i = 0; i < text_length; i++) {
        printf("%c", encoded_string[i]);
    }

    return 0;
}