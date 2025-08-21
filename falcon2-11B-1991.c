//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <limits.h>

// Define a struct to represent a Huffman code
struct HuffmanCode {
    char symbol;
    char code[256];
};

// Define a function to generate a Huffman code for a given symbol
static void generateHuffmanCode(struct HuffmanCode *code, char symbol) {
    // Get the ASCII value of the symbol
    int asciiVal = (int) symbol;

    // Generate a random number between 0 and 255
    int randomNum = rand() % 256;

    // Set the code to the ASCII value of the symbol
    strcpy(code->code, (char *) &asciiVal);

    // Add 1 to the random number to get the index of the code in the Huffman tree
    randomNum++;

    // Generate a Huffman code for the random number
    generateHuffmanCode(code, randomNum);
}

// Define a function to generate a Huffman tree from a list of symbols
static struct HuffmanCode *generateHuffmanTree(char *symbols, int numSymbols) {
    struct HuffmanCode *tree = malloc(numSymbols * sizeof(struct HuffmanCode));
    assert(tree!= NULL);

    // Sort the symbols in descending order of frequency
    int *frequency = malloc(numSymbols * sizeof(int));
    assert(frequency!= NULL);

    for (int i = 0; i < numSymbols; i++) {
        frequency[i] = 0;
    }

    for (int i = 0; i < numSymbols; i++) {
        int j = 0;
        for (; j < numSymbols; j++) {
            if (symbols[j] < symbols[i]) {
                break;
            }
        }
        frequency[i] = j;
    }

    for (int i = 0; i < numSymbols; i++) {
        tree[i].symbol = symbols[i];
        tree[i].code[0] = '\0';
        generateHuffmanCode(&tree[i], (char) tree[i].symbol);
    }

    // Build the Huffman tree
    struct HuffmanCode *left = tree;
    struct HuffmanCode *right = tree;

    while (left->symbol!= '\0') {
        while (right->symbol!= '\0') {
            if (frequency[left->symbol] < frequency[right->symbol]) {
                struct HuffmanCode *temp = left;
                left = right;
                right = temp;
            } else if (frequency[left->symbol] > frequency[right->symbol]) {
                break;
            }
        }
        struct HuffmanCode *parent = malloc(sizeof(struct HuffmanCode));
        assert(parent!= NULL);
        parent->symbol = left->symbol;
        parent->code[0] = '\0';
        generateHuffmanCode(parent, (char) parent->symbol);
        free(left);
        left = parent;
    }

    // Free the frequency array
    free(frequency);

    return tree;
}

// Define a function to compress a string using the Huffman tree
static char *compress(char *string, struct HuffmanCode *tree, int numSymbols) {
    int index = 0;
    int length = strlen(string);
    char *result = malloc(length * sizeof(char));
    assert(result!= NULL);

    for (int i = 0; i < length; i++) {
        int asciiVal = (int) string[i];
        result[i] = tree[asciiVal].code[index];
        index++;
    }

    return result;
}

// Define a function to decompress a string using the Huffman tree
static char *decompress(char *string, struct HuffmanCode *tree, int numSymbols) {
    int index = 0;
    int length = strlen(string);
    char *result = malloc(length * sizeof(char));
    assert(result!= NULL);

    for (int i = 0; i < length; i++) {
        int asciiVal = (int) string[i];
        result[i] = tree[asciiVal].symbol;
    }

    return result;
}

// Define a function to print a Huffman tree
static void printHuffmanTree(struct HuffmanCode *tree, int numSymbols) {
    int i = 0;
    for (; i < numSymbols; i++) {
        printf("%d: %c\n", i, tree[i].symbol);
    }
}

int main() {
    char symbols[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int numSymbols = strlen(symbols);

    // Generate the Huffman tree
    struct HuffmanCode *tree = generateHuffmanTree(symbols, numSymbols);

    // Print the Huffman tree
    printHuffmanTree(tree, numSymbols);

    // Compress a string using the Huffman tree
    char *compressedString = compress(symbols, tree, numSymbols);

    // Decompress the compressed string using the Huffman tree
    char *decompressedString = decompress(compressedString, tree, numSymbols);

    // Print the compressed and decompressed strings
    printf("Compressed String: %s\n", compressedString);
    printf("Decompressed String: %s\n", decompressedString);

    // Free the memory allocated for the Huffman tree
    free(tree);
    free(compressedString);
    free(decompressedString);

    return 0;
}