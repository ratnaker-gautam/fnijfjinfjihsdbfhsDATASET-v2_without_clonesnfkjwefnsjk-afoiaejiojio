//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of characters in the input string
#define MAX_CHAR 256

// Define the maximum number of nodes in the Huffman tree
#define MAX_NODES 512

// Define the Huffman code for each character
typedef struct {
    char character;
    char code[MAX_CHAR];
} HuffmanCode;

// Define the node of the Huffman tree
typedef struct {
    char character;
    int frequency;
    struct Node *left, *right;
} Node;

// Create a new node
Node *create_node(char character, int frequency) {
    Node *node = malloc(sizeof(Node));
    node->character = character;
    node->frequency = frequency;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Insert a node into the Huffman tree
void insert_node(Node **root, Node *node) {
    if (*root == NULL) {
        *root = node;
    } else if (node->frequency < (*root)->frequency) {
        insert_node(&(*root)->left, node);
    } else {
        insert_node(&(*root)->right, node);
    }
}

// Build the Huffman tree
void build_tree(Node **root, char *input, int *frequencies) {
    // Create a node for each character
    for (int i = 0; i < MAX_CHAR; i++) {
        if (frequencies[i] > 0) {
            Node *node = create_node(i, frequencies[i]);
            insert_node(root, node);
        }
    }
}

// Generate the Huffman code for each character
void generate_codes(Node *root, HuffmanCode *codes, char *code) {
    if (root->left == NULL && root->right == NULL) {
        strcpy(codes[root->character].code, code);
    } else {
        char left_code[MAX_CHAR];
        char right_code[MAX_CHAR];
        strcpy(left_code, code);
        strcpy(right_code, code);
        strcat(left_code, "0");
        strcat(right_code, "1");
        generate_codes(root->left, codes, left_code);
        generate_codes(root->right, codes, right_code);
    }
}

// Encode the input string using the Huffman code
char *encode(char *input, HuffmanCode *codes) {
    int length = strlen(input);
    char *encoded = malloc(length * MAX_CHAR);
    int index = 0;
    for (int i = 0; i < length; i++) {
        strcat(encoded, codes[input[i]].code);
        index += strlen(codes[input[i]].code);
    }
    return encoded;
}

// Decode the encoded string using the Huffman code
char *decode(char *encoded, Node *root) {
    int length = strlen(encoded);
    char *decoded = malloc(length);
    int index = 0;
    Node *current = root;
    for (int i = 0; i < length; i++) {
        if (encoded[i] == '0') {
            current = current->left;
        } else {
            current = current->right;
        }
        if (current->left == NULL && current->right == NULL) {
            decoded[index++] = current->character;
            current = root;
        }
    }
    return decoded;
}

// Free the Huffman tree
void free_tree(Node *root) {
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

// Print the Huffman code
void print_codes(HuffmanCode *codes) {
    for (int i = 0; i < MAX_CHAR; i++) {
        if (codes[i].character != '\0') {
            printf("%c: %s\n", codes[i].character, codes[i].code);
        }
    }
}

// Get the frequencies of the characters in the input string
void get_frequencies(char *input, int *frequencies) {
    for (int i = 0; i < MAX_CHAR; i++) {
        frequencies[i] = 0;
    }
    int length = strlen(input);
    for (int i = 0; i < length; i++) {
        frequencies[input[i]]++;
    }
}

int main() {
    // Get the input string
    char input[] = "Hello world";

    // Get the frequencies of the characters in the input string
    int frequencies[MAX_CHAR];
    memset(frequencies, 0, sizeof(frequencies)); // Clear the frequencies array
    get_frequencies(input, frequencies);

    // Build the Huffman tree
    Node *root = NULL;
    build_tree(&root, input, frequencies);

    // Generate the Huffman code for each character
    HuffmanCode codes[MAX_CHAR];
    memset(codes, 0, sizeof(codes)); // Clear the codes array
    generate_codes(root, codes, "");

    // Print the Huffman code
    printf("Huffman Code:\n");
    print_codes(codes);

    // Encode the input string using the Huffman code
    char *encoded = encode(input, codes);

    // Decode the encoded string using the Huffman code
    char *decoded = decode(encoded, root);

    // Print the encoded and decoded strings
    printf("Encoded:   %s\n", encoded);
    printf("Decoded:   %s\n", decoded);

    // Free the Huffman tree
    free_tree(root);

    return 0;
}