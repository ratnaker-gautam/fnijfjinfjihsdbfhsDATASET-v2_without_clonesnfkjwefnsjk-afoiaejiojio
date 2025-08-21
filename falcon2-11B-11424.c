//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum frequency of a character
#define MAX_FREQUENCY 1000

// Define a structure for a Huffman node
typedef struct {
    char symbol;
    int frequency;
    struct HuffmanNode* left;
    struct HuffmanNode* right;
} HuffmanNode;

// Define a function to calculate the frequency of a character
int calculateFrequency(const char* str, int length) {
    int frequency = 0;
    for (int i = 0; i < length; i++) {
        frequency += str[i];
    }
    return frequency;
}

// Define a function to build the Huffman tree
HuffmanNode* buildHuffmanTree(int frequencies[], int length) {
    int i, j, k, m, min;
    HuffmanNode* root = NULL;

    // Sort the frequencies in descending order
    for (i = 0; i < length; i++) {
        for (j = i + 1; j < length; j++) {
            if (frequencies[j] < frequencies[i]) {
                min = i;
                i = j;
                j = min;
            }
        }
    }

    // Create the root node
    root = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    root->symbol = '\0';
    root->frequency = frequencies[i];
    root->left = NULL;
    root->right = NULL;

    // Recursively build the Huffman tree
    for (i = 0; i < length; i++) {
        if (frequencies[i] == root->frequency) {
            break;
        }
    }
    m = i;
    k = i;
    while (m >= 0 && k < length) {
        min = k;
        k = m + 1;
        for (j = k; j < length; j++) {
            if (frequencies[j] < frequencies[min]) {
                min = j;
            }
        }
        m = k;
        k = min;
    }

    // Create the left and right nodes
    HuffmanNode* left = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    HuffmanNode* right = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    left->symbol = '\0';
    left->frequency = frequencies[min];
    left->left = NULL;
    left->right = NULL;
    right->symbol = '\0';
    right->frequency = frequencies[k] + 1;
    right->left = NULL;
    right->right = NULL;

    // Connect the left and right nodes to the root node
    root->left = left;
    root->right = right;
    return root;
}

// Define a function to calculate the Huffman code for a symbol
char* calculateHuffmanCode(HuffmanNode* root, const char* str, int length) {
    char* code = (char*)malloc(sizeof(char) * length);
    int i;
    for (i = 0; i < length; i++) {
        if (str[i] == '\0') {
            break;
        }
        HuffmanNode* current = root;
        while (current->symbol!= str[i]) {
            if (str[i] < current->symbol) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        code[i] = current->symbol;
    }
    return code;
}

// Define a function to compress a string using Huffman coding
char* compressString(const char* str, int length) {
    int frequencies[MAX_FREQUENCY];
    for (int i = 0; i < length; i++) {
        frequencies[str[i]]++;
    }
    int root = buildHuffmanTree(frequencies, length);
    return calculateHuffmanCode(root, str, length);
}

// Define a function to decompress a string using Huffman decoding
char* decompressString(const char* str, int length) {
    HuffmanNode* root = buildHuffmanTree(0, 0);
    int i;
    for (i = 0; i < length; i++) {
        if (str[i] == '\0') {
            break;
        }
        HuffmanNode* current = root;
        while (current->symbol!= str[i]) {
            if (str[i] < current->symbol) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        if (current->left!= NULL) {
            root = current->left;
        } else {
            root = current->right;
        }
    }
    return str;
}

int main() {
    const char* str = "AAABBBCCCDDDD";
    int length = strlen(str);
    char* compressedStr = compressString(str, length);
    printf("Compressed string: %s\n", compressedStr);
    free(compressedStr);
    char* decompressedStr = decompressString(compressedStr, length);
    printf("Decompressed string: %s\n", decompressedStr);
    free(decompressedStr);
    return 0;
}