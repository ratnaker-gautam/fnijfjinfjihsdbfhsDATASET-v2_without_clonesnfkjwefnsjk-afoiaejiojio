//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: creative
// Huffman Coding Example Program
#include <stdio.h>
#include <stdlib.h>

// Structure to store a node in the Huffman tree
struct Node {
    int freq; // Frequency of the character
    char data; // Character value
    struct Node *left; // Left child
    struct Node *right; // Right child
};

// Function to create a new node
struct Node* newNode(char data, int freq) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a node into the Huffman tree
void insertNode(struct Node** root, struct Node* node) {
    // If the tree is empty
    if (*root == NULL) {
        *root = node;
        return;
    }
    // If the node is already present
    if ((*root)->data == node->data) {
        (*root)->freq += node->freq;
        return;
    }
    // If the node should be inserted to the left of the root
    if ((*root)->freq > node->freq) {
        insertNode(&(*root)->left, node);
    }
    // If the node should be inserted to the right of the root
    else {
        insertNode(&(*root)->right, node);
    }
}

// Function to create the Huffman tree
void createHuffmanTree(struct Node** root, char* text, int size) {
    // Create a priority queue to store the nodes of the tree
    struct Node** queue = (struct Node**)malloc(sizeof(struct Node*) * size);
    int front = 0;
    int rear = -1;
    // Iterate over the input text
    for (int i = 0; i < size; i++) {
        // Check if the character is already present in the tree
        struct Node* temp = *root;
        while (temp != NULL) {
            if (temp->data == text[i]) {
                temp->freq++;
                break;
            }
            if (temp->data < text[i]) {
                temp = temp->right;
            } else {
                temp = temp->left;
            }
        }
        // If the character is not present in the tree, create a new node
        if (temp == NULL) {
            rear++;
            queue[rear] = newNode(text[i], 1);
            insertNode(root, queue[rear]);
        }
    }
    // Create the Huffman tree
    while (front < rear) {
        // Get the two nodes with the least frequency
        struct Node* node1 = queue[front++];
        struct Node* node2 = queue[front++];
        // Create a new node with the sum of the frequencies
        struct Node* node = newNode('*', node1->freq + node2->freq);
        // Insert the new node into the tree
        insertNode(root, node);
        // Insert the two child nodes into the tree
        node->left = node1;
        node->right = node2;
    }
}

// Function to encode the input text
void encode(struct Node* root, char* text, int size, char* encodedText) {
    // Iterate over the input text
    for (int i = 0; i < size; i++) {
        // Find the path to the character in the tree
        struct Node* temp = root;
        while (temp->data != text[i]) {
            if (temp->data < text[i]) {
                temp = temp->right;
            } else {
                temp = temp->left;
            }
        }
        // Append the binary representation of the path to the encoded text
        char* binary = "";
        while (temp != NULL) {
            if (temp->left == NULL) {
                binary = strcat(binary, "0");
            } else {
                binary = strcat(binary, "1");
            }
            temp = temp->left;
        }
        encodedText = strcat(encodedText, binary);
    }
}

// Function to decode the encoded text
void decode(struct Node* root, char* encodedText, int size, char* decodedText) {
    // Iterate over the encoded text
    for (int i = 0; i < size; i++) {
        // Find the character corresponding to the binary representation
        struct Node* temp = root;
        for (int j = 0; j < strlen(encodedText); j++) {
            if (encodedText[j] == '0') {
                temp = temp->left;
            } else {
                temp = temp->right;
            }
        }
        // Append the character to the decoded text
        decodedText[i] = temp->data;
    }
}

// Main function to run the program
int main() {
    // Input text
    char* text = "this is an example for huffman coding";
    int size = strlen(text);
    // Create a new Huffman tree
    struct Node* root = NULL;
    createHuffmanTree(&root, text, size);
    // Encode the input text
    char* encodedText = "";
    encode(root, text, size, encodedText);
    printf("Encoded Text: %s\n", encodedText);
    // Decode the encoded text
    char* decodedText = (char*)malloc(sizeof(char) * size);
    decode(root, encodedText, size, decodedText);
    printf("Decoded Text: %s\n", decodedText);
    return 0;
}