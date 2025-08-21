//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HEIGHT 256

typedef struct Node {
    struct Node* left;
    struct Node* right;
    char symbol;
    int frequency;
} Node;

void insert(Node* node, char symbol, int frequency) {
    if (node == NULL) {
        node = (Node*)malloc(sizeof(Node));
        node->left = NULL;
        node->right = NULL;
        node->symbol = symbol;
        node->frequency = frequency;
    } else if (frequency < node->frequency) {
        insert(node->left, symbol, frequency);
    } else {
        insert(node->right, symbol, frequency);
    }
}

void huffman_encode(Node* node, char* encoded_string) {
    if (node->left == NULL && node->right == NULL) {
        encoded_string[0] = node->symbol;
        encoded_string[1] = '\0';
    } else {
        char left_encoded_string[MAX_TREE_HEIGHT];
        char right_encoded_string[MAX_TREE_HEIGHT];

        huffman_encode(node->left, left_encoded_string);
        huffman_encode(node->right, right_encoded_string);

        int total_length = strlen(left_encoded_string) + strlen(right_encoded_string) + 1;
        encoded_string = (char*)realloc(encoded_string, total_length);

        strcpy(encoded_string, left_encoded_string);
        strcat(encoded_string, right_encoded_string);
        encoded_string[total_length - 1] = node->symbol;
        encoded_string[total_length] = '\0';
    }
}

int main() {
    char text[] = "ABACAABACA";
    int text_length = strlen(text);

    Node* root = NULL;
    for (int i = 0; i < text_length; i++) {
        insert(root, text[i], 1);
    }

    char* encoded_string = (char*)malloc(MAX_TREE_HEIGHT);
    huffman_encode(root, encoded_string);

    printf("%s\n", encoded_string);

    return 0;
}