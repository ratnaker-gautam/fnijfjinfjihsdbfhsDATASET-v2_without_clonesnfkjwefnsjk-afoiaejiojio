//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: protected
/*
 * C Huffman Coding Implementation
 *
 * This program takes a string as input and encodes it using Huffman coding.
 * The encoded string is then printed to the console.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Structures to represent the Huffman tree and the encoded string.
 */
typedef struct huffman_node {
    char symbol;
    int frequency;
    struct huffman_node *left;
    struct huffman_node *right;
} huffman_node;

typedef struct encoded_string {
    char *str;
    int size;
} encoded_string;

/*
 * Function to create a new Huffman tree node.
 */
huffman_node *new_huffman_node(char symbol, int frequency) {
    huffman_node *node = malloc(sizeof(huffman_node));
    node->symbol = symbol;
    node->frequency = frequency;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/*
 * Function to create a new encoded string.
 */
encoded_string *new_encoded_string(int size) {
    encoded_string *str = malloc(sizeof(encoded_string));
    str->str = malloc(size + 1);
    str->size = size;
    return str;
}

/*
 * Function to add a character to the encoded string.
 */
void add_char_to_encoded_string(encoded_string *str, char c) {
    str->str[str->size] = c;
    str->size++;
}

/*
 * Function to encode a character using Huffman coding.
 */
void encode_char(encoded_string *str, char c, huffman_node *root) {
    huffman_node *current = root;
    while (current != NULL) {
        if (current->symbol == c) {
            add_char_to_encoded_string(str, current->symbol);
            return;
        }
        if (current->left != NULL && current->left->symbol == c) {
            add_char_to_encoded_string(str, current->left->symbol);
            return;
        }
        if (current->right != NULL && current->right->symbol == c) {
            add_char_to_encoded_string(str, current->right->symbol);
            return;
        }
        current = current->left != NULL ? current->left : current->right;
    }
}

/*
 * Function to decode a character using Huffman coding.
 */
char decode_char(encoded_string *str, huffman_node *root) {
    huffman_node *current = root;
    while (current != NULL) {
        if (current->symbol == str->str[str->size]) {
            return current->symbol;
        }
        if (current->left != NULL && current->left->symbol == str->str[str->size]) {
            return current->left->symbol;
        }
        if (current->right != NULL && current->right->symbol == str->str[str->size]) {
            return current->right->symbol;
        }
        current = current->left != NULL ? current->left : current->right;
    }
    return 0;
}

/*
 * Function to build the Huffman tree.
 */
huffman_node *build_huffman_tree(char *str) {
    int n = strlen(str);
    huffman_node *root = NULL;
    huffman_node *nodes[n];
    for (int i = 0; i < n; i++) {
        nodes[i] = new_huffman_node(str[i], 1);
    }
    while (n > 1) {
        int min1 = 0, min2 = 0;
        for (int i = 1; i < n; i++) {
            if (nodes[i]->frequency < nodes[min1]->frequency) {
                min1 = i;
            }
        }
        for (int i = 1; i < n; i++) {
            if (nodes[i]->frequency < nodes[min2]->frequency && i != min1) {
                min2 = i;
            }
        }
        huffman_node *parent = new_huffman_node(0, nodes[min1]->frequency + nodes[min2]->frequency);
        parent->left = nodes[min1];
        parent->right = nodes[min2];
        nodes[min1] = nodes[n - 1];
        nodes[min2] = nodes[n - 2];
        n -= 2;
        if (root == NULL) {
            root = parent;
        }
    }
    return root;
}

/*
 * Main function.
 */
int main() {
    char str[] = "hello world";
    huffman_node *root = build_huffman_tree(str);
    encoded_string *encoded = new_encoded_string(strlen(str));
    for (int i = 0; i < strlen(str); i++) {
        encode_char(encoded, str[i], root);
    }
    printf("Encoded string: ");
    for (int i = 0; i < encoded->size; i++) {
        printf("%c", encoded->str[i]);
    }
    printf("\n");
    huffman_node *current = root;
    while (current != NULL) {
        printf("%c: %d\n", current->symbol, current->frequency);
        current = current->left != NULL ? current->left : current->right;
    }
    return 0;
}