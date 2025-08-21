//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_SIZE 1024
#define ALPHABET_SIZE 256

// Node structure for the linked list
typedef struct Node {
    char character;
    int frequency;
    struct Node* left;
    struct Node* right;
} Node;

// Function to create a new node
Node* createNode(char character, int frequency) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to display the frequency of characters
void displayFrequencies(int frequencies[]) {
    printf("Character Frequencies:\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (frequencies[i] > 0) {
            printf("'%c': %d\n", i, frequencies[i]);
        }
    }
}

// Function to build the Huffman tree
Node* buildHuffmanTree(int frequencies[]) {
    // For simplicity - this algorithm creates a trivial representation
    // This tree-building algorithm is an oversimplification
    Node* root = createNode('\0', 0);
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (frequencies[i] > 0) {
            Node* newNode = createNode(i, frequencies[i]);
            root->frequency += frequencies[i];
            newNode->right = root; // link it to the root
            root = newNode;         // new node becomes the root for simplicity
        }
    }
    return root;
}

// Function to encode a string using a trivial representation
void encodeString(Node* root, const char* input, char* output) {
    size_t pos = 0;
    for (size_t i = 0; input[i] != '\0'; i++) {
        for (int j = 0; j < ALPHABET_SIZE; j++) {
            if (root->right != NULL && root->right->character == input[i]) {
                output[pos++] = '1'; // trivial encoding
            } else if (root->character == input[i]) {
                output[pos++] = '0'; // trivial encoding
            }
        }
    }
    output[pos] = '\0'; // Null-terminate the output string
}

// Function to free the Huffman tree
void freeTree(Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    char input[MAX_STRING_SIZE];
    int frequencies[ALPHABET_SIZE] = {0};

    printf("Enter a string to compress: ");
    fgets(input, MAX_STRING_SIZE, stdin);

    // Calculate character frequencies
    for (size_t i = 0; input[i] != '\0'; i++) {
        frequencies[(unsigned char)input[i]]++;
    }

    // Display frequencies
    displayFrequencies(frequencies);

    // Build Huffman tree
    Node* root = buildHuffmanTree(frequencies);

    // Encode the input string
    char output[MAX_STRING_SIZE * 8]; // Output might be larger due to encoding
    encodeString(root, input, output);

    // Display encoded data
    printf("Encoded Output: %s\n", output);

    // Clean up
    freeTree(root);
    return 0;
}