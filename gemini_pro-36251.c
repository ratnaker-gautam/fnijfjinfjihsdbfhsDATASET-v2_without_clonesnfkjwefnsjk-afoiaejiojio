//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node of a Huffman tree
typedef struct node {
    char data;
    int freq;
    struct node *left;
    struct node *right;
} node;

// Comparator function for priority queue
int compare(const void *a, const void *b) {
    return ((node *)a)->freq - ((node *)b)->freq;
}

// Build a Huffman tree
node *build_tree(char *str, int size) {
    int i;
    // Create a priority queue of nodes
    node *nodes = (node *)malloc(sizeof(node) * size);
    for (i = 0; i < size; i++) {
        nodes[i].data = str[i];
        nodes[i].freq = 1;
        nodes[i].left = NULL;
        nodes[i].right = NULL;
    }
    qsort(nodes, size, sizeof(node), compare);

    // Build the tree
    while (size > 1) {
        node *n1 = &nodes[0];
        node *n2 = &nodes[1];
        node *n = (node *)malloc(sizeof(node));
        n->data = '\0';
        n->freq = n1->freq + n2->freq;
        n->left = n1;
        n->right = n2;
        nodes[0] = *n;
        nodes[1] = nodes[size - 1];
        size--;
        qsort(nodes, size, sizeof(node), compare);
    }
    return &nodes[0];
}

// Encode a string using a Huffman tree
char *encode(node *tree, char *str, int size) {
    int i;
    char *encoded = (char *)malloc(sizeof(char) * size * 10);
    int index = 0;
    node *current = tree;
    for (i = 0; i < size; i++) {
        current = tree;
        while (current->data != str[i]) {
            if (str[i] < current->data) {
                current = current->left;
                encoded[index++] = '0';
            } else {
                current = current->right;
                encoded[index++] = '1';
            }
        }
    }
    encoded[index] = '\0';
    return encoded;
}

// Decode a string using a Huffman tree
char *decode(node *tree, char *encoded) {
    int i;
    char *decoded = (char *)malloc(sizeof(char) * strlen(encoded));
    int index = 0;
    node *current = tree;
    for (i = 0; i < strlen(encoded); i++) {
        if (encoded[i] == '0') {
            current = current->left;
        } else {
            current = current->right;
        }
        if (current->left == NULL && current->right == NULL) {
            decoded[index++] = current->data;
            current = tree;
        }
    }
    decoded[index] = '\0';
    return decoded;
}

int main() {
    char str[] = "Huffman coding is a lossless data compression algorithm";
    int size = strlen(str);

    // Build the Huffman tree
    node *tree = build_tree(str, size);

    // Encode the string
    char *encoded = encode(tree, str, size);

    // Decode the string
    char *decoded = decode(tree, encoded);

    // Print the original, encoded, and decoded strings
    printf("Original string: %s\n", str);
    printf("Encoded string: %s\n", encoded);
    printf("Decoded string: %s\n", decoded);

    return 0;
}