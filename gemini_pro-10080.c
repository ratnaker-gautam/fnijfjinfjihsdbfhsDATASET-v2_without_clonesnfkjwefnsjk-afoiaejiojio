//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int freq;
    char data;
    struct node *left;
    struct node *right;
} node;

node *create_node(char data, int freq) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->freq = freq;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

node *insert_node(node *root, node *new_node) {
    if (root == NULL) {
        root = new_node;
    } else if (new_node->freq < root->freq) {
        root->left = insert_node(root->left, new_node);
    } else {
        root->right = insert_node(root->right, new_node);
    }
    return root;
}

void print_codes(node *root, char *code) {
    if (root == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->data, code);
        return;
    }
    print_codes(root->left, strcat(code, "0"));
    print_codes(root->right, strcat(code, "1"));
}

void free_tree(node *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main() {
    char input[] = "Huffman Coding is a lossless data compression algorithm";
    int freq[256] = {0};
    for (int i = 0; input[i] != '\0'; i++) {
        freq[input[i]]++;
    }

    node *root = NULL;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            root = insert_node(root, create_node(i, freq[i]));
        }
    }

    char code[256] = {0};
    print_codes(root, code);

    free_tree(root);
    return 0;
}