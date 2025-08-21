//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to represent a node in the Huffman tree
struct Node {
    char character;
    int frequency;
    struct Node* left;
    struct Node* right;
};

// Function to build the Huffman tree
void build_tree(struct Node** root, struct Node* current, int frequency) {
    if (current->frequency == 0) {
        return;
    }

    if (current->left!= NULL && current->right!= NULL) {
        // Create new nodes and add them to the tree
        struct Node* left_node = (struct Node*) malloc(sizeof(struct Node));
        struct Node* right_node = (struct Node*) malloc(sizeof(struct Node));

        left_node->character = current->left->character;
        left_node->frequency = current->left->frequency;
        left_node->left = NULL;
        left_node->right = NULL;

        right_node->character = current->right->character;
        right_node->frequency = current->right->frequency;
        right_node->left = NULL;
        right_node->right = NULL;

        // Add the new nodes to the tree
        current->left->right = left_node;
        current->left->left = right_node;
        current->right = NULL;

        // Recursively build the trees for the left and right nodes
        build_tree(&current->left, left_node, frequency);
        build_tree(&current->right, right_node, frequency);
    }
}

// Function to calculate the frequency of each character in the string
int calculate_frequency(char* string, struct Node** root, int size) {
    int frequency[26] = {0};

    for (int i = 0; i < size; i++) {
        frequency[string[i] - 'a']++;
    }

    // Create a new node for each character in the string
    struct Node* current = (struct Node*) malloc(sizeof(struct Node));
    for (int i = 0; i < 26; i++) {
        if (frequency[i] == 0) {
            continue;
        }

        current->character = i + 'a';
        current->frequency = frequency[i];
        current->left = NULL;
        current->right = NULL;

        // Add the new node to the root
        struct Node* parent = *root;
        while (parent->left!= NULL && parent->right!= NULL) {
            parent = parent->left;
        }

        if (parent->left == NULL) {
            parent->right = current;
        } else {
            parent->left = current;
        }

        // Recursively build the tree for the new node
        *root = current;
        build_tree(&root, current, frequency[i]);
    }

    return frequency[0];
}

// Function to compress the string using Huffman coding
void compress(char* string, struct Node* root, int size) {
    char* compressed_string = (char*) malloc(size * 2);

    // Encode the string using Huffman coding
    for (int i = 0; i < size; i++) {
        struct Node* current = root;
        while (current!= NULL) {
            if (string[i] == current->character) {
                compressed_string[i * 2] = current->left->character;
                compressed_string[i * 2 + 1] = current->right->character;
                break;
            }
            current = current->right;
        }
    }

    // Print the compressed string
    printf("Compressed string: %s\n", compressed_string);
}

int main() {
    char string[] = "banana";
    int size = strlen(string);

    // Build the Huffman tree
    struct Node* root = NULL;
    calculate_frequency(string, &root, size);

    // Compress the string
    compress(string, root, size);

    return 0;
}