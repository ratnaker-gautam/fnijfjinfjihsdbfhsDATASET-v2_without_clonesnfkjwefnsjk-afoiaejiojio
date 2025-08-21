//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: relaxed
// Huffman Coding Implementation in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Huffman Tree Node Structure
typedef struct Node {
    char data;
    int freq;
    struct Node* left;
    struct Node* right;
} Node;

// Function to create a new Huffman Tree Node
Node* createNode(char data, int freq) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a new Huffman Tree Node
void insertNode(Node** root, char data, int freq) {
    Node* node = createNode(data, freq);
    Node* curr = *root;
    if (*root == NULL) {
        *root = node;
        return;
    }
    while (curr != NULL) {
        if (node->freq < curr->freq) {
            if (curr->left == NULL) {
                curr->left = node;
                break;
            }
            curr = curr->left;
        } else {
            if (curr->right == NULL) {
                curr->right = node;
                break;
            }
            curr = curr->right;
        }
    }
}

// Function to traverse the Huffman Tree
void traverseTree(Node* root) {
    if (root == NULL) {
        return;
    }
    traverseTree(root->left);
    printf("%c: %d\n", root->data, root->freq);
    traverseTree(root->right);
}

// Function to encode a given string
void encode(Node* root, char* input, char* output) {
    int i, j;
    for (i = 0, j = 0; input[i] != '\0'; i++) {
        Node* curr = root;
        while (curr != NULL) {
            if (input[i] == curr->data) {
                break;
            }
            if (input[i] < curr->data) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }
        if (curr != NULL) {
            output[j++] = curr->data;
        }
    }
    output[j] = '\0';
}

// Function to decode a given string
void decode(Node* root, char* input, char* output) {
    int i, j;
    for (i = 0, j = 0; input[i] != '\0'; i++) {
        Node* curr = root;
        while (curr != NULL) {
            if (input[i] == curr->data) {
                break;
            }
            if (input[i] < curr->data) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }
        if (curr != NULL) {
            output[j++] = curr->data;
        }
    }
    output[j] = '\0';
}

// Main function to test the Huffman Coding Implementation
int main() {
    Node* root = NULL;
    char input[] = "Hello World";
    char output[100];

    // Insert the characters of the input string into the Huffman Tree
    for (int i = 0; i < strlen(input); i++) {
        insertNode(&root, input[i], 1);
    }

    // Traverse the Huffman Tree
    traverseTree(root);

    // Encode the input string
    encode(root, input, output);
    printf("Encoded String: %s\n", output);

    // Decode the encoded string
    decode(root, output, output);
    printf("Decoded String: %s\n", output);

    return 0;
}