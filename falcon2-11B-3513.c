//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for a node in the Huffman tree
typedef struct node {
    int freq;
    char symbol;
    struct node* left;
    struct node* right;
} Node;

// Function to create a new node
Node* newNode(int freq, char symbol) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->freq = freq;
    node->symbol = symbol;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to build the Huffman tree
Node* buildHuffmanTree(Node* root, Node** left, Node** right) {
    if (!(*left && *right)) {
        *left = *right = newNode(root->freq, root->symbol);
    } else {
        Node* leftNode = *left;
        Node* rightNode = *right;
        root->left = buildHuffmanTree(leftNode, &leftNode->left, &leftNode->right);
        root->right = buildHuffmanTree(rightNode, &rightNode->left, &rightNode->right);
    }
    return root;
}

// Function to print the Huffman tree in preorder traversal
void printHuffmanTree(Node* root) {
    if (root!= NULL) {
        printf("%c", root->symbol);
        printHuffmanTree(root->left);
        printHuffmanTree(root->right);
    }
}

// Function to encode a symbol using Huffman coding
int encode(Node* root, char symbol) {
    if (root == NULL) {
        return -1;
    } else if (root->symbol == symbol) {
        return root->freq;
    } else {
        return encode(root->left, symbol) + encode(root->right, symbol);
    }
}

// Function to decode a bit sequence using Huffman coding
int decode(Node* root, int bitSequence) {
    if (root == NULL) {
        return -1;
    } else if (bitSequence == root->freq) {
        return root->symbol;
    } else if (bitSequence == root->freq + 1) {
        return decode(root->left, bitSequence - root->freq);
    } else {
        return decode(root->right, bitSequence - root->freq - 1);
    }
}

int main() {
    // Example data
    char data[] = "abracadabra";
    int dataLength = strlen(data);

    // Count the frequency of each symbol
    int frequency[256] = {0};
    for (int i = 0; i < dataLength; i++) {
        frequency[data[i]]++;
    }

    // Create a Huffman tree
    Node* root = NULL;
    buildHuffmanTree(root, &root->left, &root->right);

    // Print the Huffman tree
    printf("Huffman Tree:\n");
    printHuffmanTree(root);

    // Encode the data using Huffman coding
    int encodedData[dataLength];
    for (int i = 0; i < dataLength; i++) {
        encodedData[i] = encode(root, data[i]);
    }

    // Print the encoded data
    printf("Encoded Data:\n");
    for (int i = 0; i < dataLength; i++) {
        printf("%c (%d)", data[i], encodedData[i]);
    }

    // Decode the encoded data using Huffman coding
    int decodedData[dataLength];
    for (int i = 0; i < dataLength; i++) {
        decodedData[i] = decode(root, encodedData[i]);
    }

    // Print the decoded data
    printf("\nDecoded Data:\n");
    for (int i = 0; i < dataLength; i++) {
        printf("%c", decodedData[i]);
    }

    // Free memory
    for (int i = 0; i < dataLength; i++) {
        free(data[i]);
    }
    free(root);

    return 0;
}