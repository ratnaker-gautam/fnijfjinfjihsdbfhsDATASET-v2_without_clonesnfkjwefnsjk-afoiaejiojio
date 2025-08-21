//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int freq;
    char ch;
    struct node *left, *right;
} node;

node *create_node(int freq, char ch) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->freq = freq;
    new_node->ch = ch;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

node *insert(node *root, node *new_node) {
    if (root == NULL) {
        root = new_node;
    } else {
        if (new_node->freq < root->freq) {
            root->left = insert(root->left, new_node);
        } else {
            root->right = insert(root->right, new_node);
        }
    }
    return root;
}

void encode(node *root, char *code, char **codes, int top) {
    if (root->left) {
        code[top] = '0';
        encode(root->left, code, codes, top + 1);
    }
    if (root->right) {
        code[top] = '1';
        encode(root->right, code, codes, top + 1);
    }
    if (root->left == NULL && root->right == NULL) {
        codes[root->ch] = (char *)malloc(top + 1);
        strncpy(codes[root->ch], code, top);
        codes[root->ch][top] = '\0';
    }
}

void decode(node *root, int top, char *encoded_message) {
    if (root->left) {
        if (encoded_message[top] == '0') {
            decode(root->left, top + 1, encoded_message);
        } else {
            decode(root->right, top + 1, encoded_message);
        }
    } else if (root->right) {
        if (encoded_message[top] == '1') {
            decode(root->right, top + 1, encoded_message);
        } else {
            decode(root->left, top + 1, encoded_message);
        }
    } else {
        printf("%c", root->ch);
    }
}

void build_huffman_tree(char *message, int n) {
    int freq[256] = {0};
    for (int i = 0; i < n; i++) {
        freq[message[i]]++;
    }
    node *root = NULL;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            root = insert(root, create_node(freq[i], (char)i));
        }
    }
    char code[n];
    char *codes[256];
    for (int i = 0; i < 256; i++) {
        codes[i] = NULL;
    }
    encode(root, code, codes, 0);
    printf("Huffman Encoding:\n");
    for (int i = 0; i < n; i++) {
        printf("%c: %s\n", message[i], codes[message[i]]);
    }
    printf("\nEncoded Message:\n");
    char encoded_message[n * 8 + 1];
    int top = 0;
    for (int i = 0; i < n; i++) {
        strcat(encoded_message, codes[message[i]]);
        top += strlen(codes[message[i]]);
    }
    encoded_message[top] = '\0';
    printf("%s\n", encoded_message);
    top = 0;
    printf("\nDecoded Message:\n");
    decode(root, top, encoded_message);
}

int main() {
    printf("Welcome to the Happy Huffman Coding Adventure!\n");
    char message[] = "Hello, world!";
    printf("Your message: %s\n", message);
    build_huffman_tree(message, strlen(message));
    return 0;
}