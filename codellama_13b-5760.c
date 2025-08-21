//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256

// Structure to represent a node in the Huffman tree
typedef struct node {
    char c; // Character represented by the node
    int freq; // Frequency of the character
    struct node *left; // Pointer to the left child
    struct node *right; // Pointer to the right child
} Node;

// Function to create a new node
Node* create_node(char c, int freq) {
    Node *node = malloc(sizeof(Node));
    node->c = c;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a new node into the Huffman tree
void insert_node(Node *root, char c, int freq) {
    if (root == NULL) {
        root = create_node(c, freq);
        return;
    }

    if (root->freq > freq) {
        if (root->left == NULL) {
            root->left = create_node(c, freq);
        } else {
            insert_node(root->left, c, freq);
        }
    } else {
        if (root->right == NULL) {
            root->right = create_node(c, freq);
        } else {
            insert_node(root->right, c, freq);
        }
    }
}

// Function to traverse the Huffman tree and generate the Huffman codes
void traverse(Node *root, char code[MAX_CHARS], int len) {
    if (root == NULL) {
        return;
    }

    if (root->left == NULL && root->right == NULL) {
        code[len] = root->c;
        printf("%c: %s\n", root->c, code);
        return;
    }

    code[len] = '0';
    traverse(root->left, code, len + 1);
    code[len] = '1';
    traverse(root->right, code, len + 1);
}

int main() {
    // Sample input string
    char str[] = "hello world";

    // Create a frequency table
    int freq[MAX_CHARS] = {0};
    for (int i = 0; i < strlen(str); i++) {
        freq[str[i]]++;
    }

    // Create the Huffman tree
    Node *root = NULL;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (freq[i] > 0) {
            insert_node(root, i, freq[i]);
        }
    }

    // Traverse the tree and generate the Huffman codes
    char code[MAX_CHARS];
    traverse(root, code, 0);

    return 0;
}