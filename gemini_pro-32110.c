//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Shock and awe! Behold, the mighty Huffman tree!
typedef struct node {
    unsigned char symbol;
    int frequency;
    struct node *left;
    struct node *right;
} node_t;

// Prepare for the Huffman conquest!
node_t *create_node(unsigned char symbol, int frequency) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->symbol = symbol;
    new_node->frequency = frequency;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// The grand battle: conquer symbols with Huffman!
node_t *build_huffman_tree(unsigned char *symbols, int *frequencies, int size) {
    // Divide and conquer! Into the fray!
    while (size > 1) {
        // Identify the two weakest warriors!
        int min1 = -1, min2 = -1;
        for (int i = 0; i < size; i++) {
            if (min1 == -1 || frequencies[i] < frequencies[min1]) {
                min1 = i;
            } else if (min2 == -1 || frequencies[i] < frequencies[min2]) {
                min2 = i;
            }
        }

        // Form a glorious alliance!
        node_t *left_node = create_node(symbols[min1], frequencies[min1]);
        node_t *right_node = create_node(symbols[min2], frequencies[min2]);
        node_t *parent_node = create_node(0, frequencies[min1] + frequencies[min2]);
        parent_node->left = left_node;
        parent_node->right = right_node;

        // Replace the vanquished with the victorious!
        symbols[min1] = symbols[size - 1];
        frequencies[min1] = frequencies[size - 1];
        symbols[min2] = parent_node->symbol;
        frequencies[min2] = parent_node->frequency;
        size--;
    }

    // Behold, the mighty Huffman emperor stands alone!
    return symbols;
}

// Traverse the Huffman realm, encoding symbols!
void encode_symbols(node_t *huffman_tree, unsigned char *symbols, int *frequencies, int size) {
    // Prepare for the encoding crusade!
    char code[size * 8 + 1];
    code[size * 8] = '\0';

    // Conquer each symbol with Huffman's might!
    for (int i = 0; i < size; i++) {
        int index = 0;
        node_t *current_node = huffman_tree;

        // March through the Huffman fortress to encode each symbol!
        while (current_node->left != NULL || current_node->right != NULL) {
            if (symbols[i] == current_node->left->symbol) {
                code[index++] = '0';
                current_node = current_node->left;
            } else if (symbols[i] == current_node->right->symbol) {
                code[index++] = '1';
                current_node = current_node->right;
            }
        }

        // Victory is assured! Print the encoded code for each symbol!
        printf("%s\n", code);
    }
}

// Witness the compressed magic!
int main() {
    // Gather the symbols and their frequency from the battlefield!
    unsigned char symbols[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int frequencies[] = {5, 9, 12, 13, 16, 4};
    int size = sizeof(symbols) / sizeof(symbols[0]);

    // Deploy the Huffman army!
    node_t *huffman_tree = build_huffman_tree(symbols, frequencies, size);

    // Engage the encoding legions!
    encode_symbols(huffman_tree, symbols, frequencies, size);

    // Victory is ours! The symbols have been compressed!
    printf("Symbols compressed with the power of Huffman!\n");

    return 0;
}