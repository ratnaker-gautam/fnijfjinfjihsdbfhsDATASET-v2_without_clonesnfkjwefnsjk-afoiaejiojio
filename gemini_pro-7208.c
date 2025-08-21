//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

typedef struct node {
    char c;
    int freq;
    struct node *left;
    struct node *right;
} node;

node *create_node(char c, int freq) {
    node *n = (node *)malloc(sizeof(node));
    n->c = c;
    n->freq = freq;
    n->left = n->right = NULL;
    return n;
}

node *insert_node(node *root, node *n) {
    if (root == NULL) {
        return n;
    }
    if (n->freq < root->freq) {
        root->left = insert_node(root->left, n);
    } else {
        root->right = insert_node(root->right, n);
    }
    return root;
}

void print_tree(node *root) {
    if (root == NULL) {
        return;
    }
    printf("%c: %d\n", root->c, root->freq);
    print_tree(root->left);
    print_tree(root->right);
}

void free_tree(node *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

void build_huffman_tree(char *str, node **root) {
    // Calculate the frequency of each character
    int freq[MAX_CHAR] = {0};
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        freq[str[i]]++;
    }

    // Create a node for each character
    for (int i = 0; i < MAX_CHAR; i++) {
        if (freq[i] > 0) {
            *root = insert_node(*root, create_node(i, freq[i]));
        }
    }
}

void print_codes(node *root, char *code) {
    if (root == NULL) {
        return;
    }
    if (root->c != '\0') {
        printf("%c: %s\n", root->c, code);
    }
    print_codes(root->left, strcat(code, "0"));
    print_codes(root->right, strcat(code, "1"));
}

void compress(char *str, node *root) {
    char code[MAX_CHAR] = {0};
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        strcpy(code, "");
        print_codes(root, code);
        printf("%s", code);
    }
}

int main() {
    char str[] = "Hello world!";
    node *root = NULL;

    // Build the Huffman tree
    build_huffman_tree(str, &root);

    // Print the Huffman tree
    print_tree(root);

    // Print the Huffman codes
    print_codes(root, "");

    // Compress the string
    compress(str, root);

    // Free the Huffman tree
    free_tree(root);

    return 0;
}