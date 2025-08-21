//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_BITS 8

// A struct to represent a Huffman tree node
typedef struct node {
    char data;
    int bit_count;
    struct node *left;
    struct node *right;
} node;

// A function to count the number of bits required to represent a character
int countBits(char c) {
    int count = 0;
    while (c) {
        count++;
        c &= c - 1;
    }
    return count;
}

// A function to build the Huffman tree
void buildHuffmanTree(node *tree, int freq[], int num_chars) {
    int i, j;
    for (i = 0; i < num_chars; i++) {
        node *temp = tree;
        for (j = 0; j < num_chars; j++) {
            if (freq[j] < freq[i]) {
                temp = temp->left;
            } else {
                temp = temp->right;
            }
        }
        node *parent = temp;
        temp->left = NULL;
        temp->right = NULL;
        temp->data = '0';
        temp->bit_count = countBits('0');
        temp->left = parent->left;
        temp->right = parent->right;
        parent->left = temp;
        freq[i] += freq[j];
    }
}

// A function to print the Huffman tree
void printHuffmanTree(node *tree, char *str, int level, int bit_count) {
    if (tree == NULL) {
        return;
    }
    str[level] = tree->data;
    printHuffmanTree(tree->left, str, level + 1, bit_count);
    printHuffmanTree(tree->right, str, level + 1, bit_count);
    return;
}

// A function to encode a character using the Huffman tree
char encode(char c, node *tree, int bit_count) {
    if (tree == NULL) {
        return c;
    }
    if (tree->bit_count == bit_count) {
        return tree->data;
    }
    if (tree->bit_count > bit_count) {
        return encode(c, tree->left, bit_count);
    }
    return encode(c, tree->right, bit_count);
}

// A function to decode a character using the Huffman tree
char decode(char c, node *tree, int bit_count) {
    if (tree == NULL) {
        return c;
    }
    if (tree->bit_count == bit_count) {
        return tree->data;
    }
    if (tree->bit_count > bit_count) {
        return decode(c, tree->left, bit_count);
    }
    return decode(c, tree->right, bit_count);
}

// A function to encode a string using the Huffman tree
char *encodeString(char *str, node *tree, int bit_count) {
    char *encoded_str = malloc(strlen(str) * sizeof(char));
    for (int i = 0; i < strlen(str); i++) {
        encoded_str[i] = encode(str[i], tree, bit_count);
    }
    return encoded_str;
}

// A function to decode a string using the Huffman tree
char *decodeString(char *encoded_str, node *tree, int bit_count) {
    char *decoded_str = malloc(strlen(encoded_str) * sizeof(char));
    for (int i = 0; i < strlen(encoded_str); i++) {
        decoded_str[i] = decode(encoded_str[i], tree, bit_count);
    }
    return decoded_str;
}

int main() {
    char chars[MAX_CHARS] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int freq[MAX_CHARS] = {0};
    int num_chars = strlen(chars);

    // Count the frequency of each character in the string
    for (int i = 0; i < num_chars; i++) {
        freq[chars[i] - 'A']++;
    }

    // Build the Huffman tree
    node *tree = (node *)malloc(sizeof(node));
    tree->left = NULL;
    tree->right = NULL;
    tree->data = '0';
    tree->bit_count = 0;
    buildHuffmanTree(tree, freq, num_chars);

    // Print the Huffman tree
    char str[MAX_BITS];
    printHuffmanTree(tree, str, 0, 0);
    printf("Huffman tree: %s\n", str);

    // Encode a string using the Huffman tree
    char *encoded_str = encodeString(chars, tree, 8);
    printf("Encoded string: %s\n", encoded_str);

    // Decode a string using the Huffman tree
    char *decoded_str = decodeString(encoded_str, tree, 8);
    printf("Decoded string: %s\n", decoded_str);

    // Free memory
    free(encoded_str);
    free(decoded_str);
    free(tree);

    return 0;
}