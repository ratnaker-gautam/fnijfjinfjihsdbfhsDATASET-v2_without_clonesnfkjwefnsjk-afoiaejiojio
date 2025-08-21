//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node of the Huffman tree
typedef struct node {
    int freq;
    char c;
    struct node *left;
    struct node *right;
} node;

// Comparator for nodes based on frequency
int comparator(const void *a, const void *b) {
    return ((node *)a)->freq - ((node *)b)->freq;
}

// Builds the Huffman tree
node *buildTree(char *str, int n) {
    // Create an array of nodes
    node *nodes[n];
    for (int i = 0; i < n; i++) {
        nodes[i] = (node *)malloc(sizeof(node));
        nodes[i]->freq = 1;
        nodes[i]->c = str[i];
        nodes[i]->left = NULL;
        nodes[i]->right = NULL;
    }

    // Sort the nodes based on frequency
    qsort(nodes, n, sizeof(node *), comparator);

    // Build the tree
    while (n > 1) {
        // Take the two nodes with the lowest frequencies
        node *left = nodes[0];
        node *right = nodes[1];

        // Create a new node with the combined frequency
        node *parent = (node *)malloc(sizeof(node));
        parent->freq = left->freq + right->freq;
        parent->c = '\0';  // Parent nodes have no character
        parent->left = left;
        parent->right = right;

        // Remove the two nodes from the array
        for (int i = 0; i < n - 2; i++) {
            nodes[i] = nodes[i + 2];
        }
        n--;

        // Insert the new node into the array
        nodes[n - 1] = parent;

        // Sort the nodes again
        qsort(nodes, n, sizeof(node *), comparator);
    }

    // Return the root of the tree
    return nodes[0];
}

// Traverses the tree and prints the Huffman encoding
void printCodes(node *root, char *code, int codeLength) {
    if (root == NULL) {
        return;
    }

    if (root->c != '\0') {
        printf("%c: ", root->c);
        for (int i = 0; i < codeLength; i++) {
            printf("%c", code[i]);
        }
        printf("\n");
    }

    printCodes(root->left, strcat(code, "0"), codeLength + 1);
    printCodes(root->right, strcat(code, "1"), codeLength + 1);
}

// Free the nodes of the tree
void freeTree(node *root) {
    if (root == NULL) {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    char str[] = "ABCD";
    int n = strlen(str);

    node *root = buildTree(str, n);
    char code[n];
    printCodes(root, code, 0);
    freeTree(root);

    return 0;
}