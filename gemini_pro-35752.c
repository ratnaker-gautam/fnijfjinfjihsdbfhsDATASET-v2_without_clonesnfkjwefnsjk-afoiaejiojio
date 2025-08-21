//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char character;
    int frequency;
    struct node *left;
    struct node *right;
} Node;

// Compare function for qsort()
int compare(const void *a, const void *b) {
    Node *nodeA = (Node *)a;
    Node *nodeB = (Node *)b;
    return nodeA->frequency - nodeB->frequency;
}

// Create a new node
Node *createNode(char character, int frequency) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->character = character;
    node->frequency = frequency;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Build a Huffman tree
Node *buildTree(char *text, int length) {
    // Create an array of nodes
    Node *nodes[length];

    // Count the frequency of each character
    for (int i = 0; i < length; i++) {
        int index = -1;
        for (int j = 0; j < length; j++) {
            if (nodes[j] != NULL && nodes[j]->character == text[i]) {
                index = j;
                break;
            }
        }
        if (index == -1) {
            nodes[length++] = createNode(text[i], 1);
        } else {
            nodes[index]->frequency++;
        }
    }

    // Sort the nodes by frequency
    qsort(nodes, length, sizeof(Node *), compare);

    // Build the Huffman tree
    while (length > 1) {
        // Remove the two nodes with the lowest frequencies
        Node *node1 = nodes[0];
        Node *node2 = nodes[1];
        nodes[0] = nodes[length - 1];
        nodes[1] = nodes[length - 2];
        length -= 2;

        // Create a new node with the combined frequency of the two nodes
        Node *node = createNode('\0', node1->frequency + node2->frequency);
        node->left = node1;
        node->right = node2;

        // Insert the new node into the sorted array
        int index = 0;
        while (index < length && node->frequency > nodes[index]->frequency) {
            index++;
        }
        for (int i = length; i > index; i--) {
            nodes[i] = nodes[i - 1];
        }
        nodes[index] = node;
        length++;
    }

    // Return the root of the Huffman tree
    return nodes[0];
}

// Generate a Huffman code for a given character
char *generateCode(Node *tree, char character) {
    char *code = malloc(100);
    code[0] = '\0';
    generateCodeHelper(tree, character, code);
    return code;
}

// Generate a Huffman code for a given character (helper function)
void generateCodeHelper(Node *tree, char character, char *code) {
    if (tree == NULL) {
        return;
    }
    if (tree->character == character) {
        return;
    }
    if (tree->left != NULL) {
        int length = strlen(code);
        code[length] = '0';
        code[length + 1] = '\0';
        generateCodeHelper(tree->left, character, code);
        code[length] = '\0';
    }
    if (tree->right != NULL) {
        int length = strlen(code);
        code[length] = '1';
        code[length + 1] = '\0';
        generateCodeHelper(tree->right, character, code);
        code[length] = '\0';
    }
}

// Encode a given text using Huffman coding
char *encode(Node *tree, char *text, int length) {
    char *encodedText = malloc(100);
    encodedText[0] = '\0';
    for (int i = 0; i < length; i++) {
        char *code = generateCode(tree, text[i]);
        strcat(encodedText, code);
        free(code);
    }
    return encodedText;
}

// Decode a given text using Huffman coding
char *decode(Node *tree, char *encodedText, int length) {
    char *decodedText = malloc(100);
    decodedText[0] = '\0';
    Node *currentNode = tree;
    for (int i = 0; i < length; i++) {
        if (encodedText[i] == '0') {
            currentNode = currentNode->left;
        } else if (encodedText[i] == '1') {
            currentNode = currentNode->right;
        }
        if (currentNode->character != '\0') {
            int length = strlen(decodedText);
            decodedText[length] = currentNode->character;
            decodedText[length + 1] = '\0';
            currentNode = tree;
        }
    }
    return decodedText;
}

// Free the Huffman tree
void freeTree(Node *tree) {
    if (tree == NULL) {
        return;
    }
    freeTree(tree->left);
    freeTree(tree->right);
    free(tree);
}

// Main function
int main() {
    // Get the text to encode
    char text[] = "Hello, world!";
    int length = strlen(text);

    // Build the Huffman tree
    Node *tree = buildTree(text, length);

    // Encode the text
    char *encodedText = encode(tree, text, length);

    // Decode the text
    char *decodedText = decode(tree, encodedText, strlen(encodedText));

    // Print the encoded and decoded texts
    printf("Encoded text: %s\n", encodedText);
    printf("Decoded text: %s\n", decodedText);

    // Free the Huffman tree
    freeTree(tree);

    // Free the encoded and decoded texts
    free(encodedText);
    free(decodedText);

    return 0;
}