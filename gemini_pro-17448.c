//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for Huffman tree
typedef struct node {
    int frequency;
    char character;
    struct node *left;
    struct node *right;
} node;

// Comparison function for qsort
int compareNodes(const void *a, const void *b) {
    node *na = (node *)a;
    node *nb = (node *)b;
    return na->frequency - nb->frequency;
}

// Build Huffman tree from array of characters and their frequencies
node *buildTree(char *characters, int *frequencies, int size) {
    // Create a priority queue of nodes
    node *nodes = (node *)malloc(sizeof(node) * size);
    for (int i = 0; i < size; i++) {
        nodes[i].frequency = frequencies[i];
        nodes[i].character = characters[i];
        nodes[i].left = NULL;
        nodes[i].right = NULL;
    }

    // Sort nodes by frequency
    qsort(nodes, size, sizeof(node), compareNodes);

    // Build Huffman tree
    while (size > 1) {
        // Get two nodes with lowest frequencies
        node *left = nodes;
        node *right = nodes + 1;

        // Create a new node for the parent
        node *parent = (node *)malloc(sizeof(node));
        parent->frequency = left->frequency + right->frequency;
        parent->character = '\0';
        parent->left = left;
        parent->right = right;

        // Remove the two nodes from the priority queue
        nodes = nodes + 2;
        size -= 2;

        // Insert the new node into the priority queue
        int index = size;
        while (index > 0 && parent->frequency < nodes[index - 1].frequency) {
            nodes[index] = nodes[index - 1];
            index--;
        }
        nodes[index] = *parent;
    }

    return nodes;
}

// Generate Huffman codes for characters
char **generateCodes(node *root, int size) {
    // Allocate memory for codes
    char **codes = (char **)malloc(sizeof(char *) * size);

    // Generate codes recursively
    generateCodesRecursive(root, "", codes);

    return codes;
}

// Generate Huffman codes recursively
void generateCodesRecursive(node *root, char *code, char **codes) {
    // If node is a leaf, assign code to character
    if (root->left == NULL && root->right == NULL) {
        codes[root->character - 'a'] = strdup(code);
        return;
    }

    // If node has a left child, add 0 to the code and recurse
    if (root->left != NULL) {
        char *newCode = (char *)malloc(strlen(code) + 1 + 1);
        strcpy(newCode, code);
        strcat(newCode, "0");
        generateCodesRecursive(root->left, newCode, codes);
        free(newCode);
    }

    // If node has a right child, add 1 to the code and recurse
    if (root->right != NULL) {
        char *newCode = (char *)malloc(strlen(code) + 1 + 1);
        strcpy(newCode, code);
        strcat(newCode, "1");
        generateCodesRecursive(root->right, newCode, codes);
        free(newCode);
    }
}

// Encode a string using Huffman codes
char *encode(char *string, char **codes) {
    // Allocate memory for encoded string
    char *encodedString = (char *)malloc(strlen(string) * 8 + 1);

    // Encode string character by character
    int index = 0;
    for (int i = 0; i < strlen(string); i++) {
        strcat(encodedString, codes[string[i] - 'a']);
    }

    return encodedString;
}

// Decode a string using Huffman codes
char *decode(char *encodedString, node *root) {
    // Allocate memory for decoded string
    char *decodedString = (char *)malloc(strlen(encodedString) + 1);

    // Decode string bit by bit
    node *current = root;
    int index = 0;
    for (int i = 0; i < strlen(encodedString); i++) {
        if (encodedString[i] == '0') {
            current = current->left;
        } else if (encodedString[i] == '1') {
            current = current->right;
        }

        // If current node is a leaf, add character to decoded string
        if (current->left == NULL && current->right == NULL) {
            decodedString[index++] = current->character;
            current = root;
        }
    }

    decodedString[index] = '\0';

    return decodedString;
}

// Free Huffman tree
void freeTree(node *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Free Huffman codes
void freeCodes(char **codes, int size) {
    for (int i = 0; i < size; i++) {
        free(codes[i]);
    }
    free(codes);
}

int main() {
    // Characters and their frequencies
    char characters[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int frequencies[] = {5, 9, 12, 13, 16, 45};

    // Build Huffman tree
    node *root = buildTree(characters, frequencies, sizeof(characters) / sizeof(characters[0]));

    // Generate Huffman codes
    char **codes = generateCodes(root, sizeof(characters) / sizeof(characters[0]));

    // Encode a string
    char *string = "abcabc";
    char *encodedString = encode(string, codes);

    // Decode the encoded string
    char *decodedString = decode(encodedString, root);

    // Print original string, encoded string, and decoded string
    printf("Original string: %s\n", string);
    printf("Encoded string: %s\n", encodedString);
    printf("Decoded string: %s\n", decodedString);

    // Free allocated memory
    freeTree(root);
    freeCodes(codes, sizeof(characters) / sizeof(characters[0]));
    free(encodedString);
    free(decodedString);

    return 0;
}