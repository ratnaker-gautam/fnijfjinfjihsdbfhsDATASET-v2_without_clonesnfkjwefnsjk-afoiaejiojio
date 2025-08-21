//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for Huffman tree
typedef struct node {
    char ch;
    int freq;
    struct node *left, *right;
} node_t;

// Comparator for sorting nodes by frequency
int compare(const void *a, const void *b) {
    node_t *n1 = (node_t *)a;
    node_t *n2 = (node_t *)b;
    return n1->freq - n2->freq;
}

// Build Huffman tree
node_t *build_tree(char *str) {
    int n = strlen(str);
    // Create an array of nodes, one for each unique character
    node_t *nodes = (node_t *)malloc(sizeof(node_t) * n);
    for (int i = 0; i < n; i++) {
        nodes[i].ch = str[i];
        nodes[i].freq = 1;
        nodes[i].left = nodes[i].right = NULL;
    }

    // Sort the nodes by frequency
    qsort(nodes, n, sizeof(node_t), compare);

    // Build the Huffman tree
    while (n > 1) {
        // Create a new node for the two lowest-frequency nodes
        node_t *new_node = (node_t *)malloc(sizeof(node_t));
        new_node->ch = '\0';
        new_node->freq = nodes[0].freq + nodes[1].freq;
        new_node->left = &nodes[0];
        new_node->right = &nodes[1];

        // Remove the two lowest-frequency nodes from the array
        nodes = &nodes[2];
        n--;

        // Insert the new node into the array
        int j;
        for (j = n - 1; j >= 0 && new_node->freq < nodes[j].freq; j--) {
            nodes[j + 1] = nodes[j];
        }
        nodes[j + 1] = *new_node;
        n++;
    }

    // Return the root of the Huffman tree
    return &nodes[0];
}

// Print Huffman codes
void print_codes(node_t *root, char *code, int len) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->ch, code);
        return;
    }

    code[len] = '0';
    print_codes(root->left, code, len + 1);
    code[len] = '1';
    print_codes(root->right, code, len + 1);
}

// Encode a string using Huffman coding
char *encode(char *str, node_t *root) {
    int n = strlen(str);
    char *encoded = (char *)malloc(sizeof(char) * n * 8);
    int j = 0;
    for (int i = 0; i < n; i++) {
        node_t *node = root;
        while (node->left != NULL && node->right != NULL) {
            if (str[i] == node->left->ch) {
                node = node->left;
                encoded[j++] = '0';
            } else {
                node = node->right;
                encoded[j++] = '1';
            }
        }
    }

    encoded[j] = '\0';
    return encoded;
}

// Decode a string using Huffman coding
char *decode(char *encoded, node_t *root) {
    int n = strlen(encoded);
    char *decoded = (char *)malloc(sizeof(char) * n);
    int j = 0;
    node_t *node = root;
    for (int i = 0; i < n; i++) {
        if (encoded[i] == '0') {
            node = node->left;
        } else {
            node = node->right;
        }

        if (node->left == NULL && node->right == NULL) {
            decoded[j++] = node->ch;
            node = root;
        }
    }

    decoded[j] = '\0';
    return decoded;
}

int main() {
    char str[] = "Hello World!";
    node_t *root = build_tree(str);

    char code[100];
    print_codes(root, code, 0);

    char *encoded = encode(str, root);
    printf("Encoded: %s\n", encoded);

    char *decoded = decode(encoded, root);
    printf("Decoded: %s\n", decoded);

    return 0;
}