//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: imaginative
// Huffman Coding Implementation

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Huffman Tree Node
typedef struct huffman_node {
    int freq;      // frequency of the symbol
    char symbol;   // symbol represented by the node
    struct huffman_node *left;  // left child node
    struct huffman_node *right; // right child node
} huffman_node;

// Function to create a new Huffman Node
huffman_node* create_huffman_node(int freq, char symbol) {
    huffman_node* node = malloc(sizeof(huffman_node));
    node->freq = freq;
    node->symbol = symbol;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a new node into the Huffman Tree
void insert_huffman_node(huffman_node** root, int freq, char symbol) {
    huffman_node* node = create_huffman_node(freq, symbol);
    if (*root == NULL) {
        *root = node;
        return;
    }
    huffman_node* current = *root;
    while (current != NULL) {
        if (current->freq < node->freq) {
            if (current->left == NULL) {
                current->left = node;
                break;
            } else {
                current = current->left;
            }
        } else {
            if (current->right == NULL) {
                current->right = node;
                break;
            } else {
                current = current->right;
            }
        }
    }
}

// Function to build the Huffman Tree
huffman_node* build_huffman_tree(int freq[], char symbol[]) {
    huffman_node* root = NULL;
    for (int i = 0; i < 256; i++) {
        if (freq[i] != 0) {
            insert_huffman_node(&root, freq[i], symbol[i]);
        }
    }
    return root;
}

// Function to traverse the Huffman Tree and print the codewords
void traverse_huffman_tree(huffman_node* root, char* codeword) {
    if (root == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->symbol, codeword);
        return;
    }
    codeword = strcat(codeword, "0");
    traverse_huffman_tree(root->left, codeword);
    codeword = strcat(codeword, "1");
    traverse_huffman_tree(root->right, codeword);
}

int main() {
    int freq[256] = {0};
    char symbol[256] = {0};
    // Initialize the frequency array and the symbol array
    for (int i = 0; i < 256; i++) {
        freq[i] = 0;
        symbol[i] = i;
    }
    // Update the frequency array with the actual frequencies
    char c;
    while ((c = getchar()) != EOF) {
        freq[(int)c]++;
    }
    // Build the Huffman Tree
    huffman_node* root = build_huffman_tree(freq, symbol);
    // Traverse the Huffman Tree and print the codewords
    char codeword[256] = "";
    traverse_huffman_tree(root, codeword);
    return 0;
}