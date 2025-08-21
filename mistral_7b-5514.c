//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct Node {
    char symbol;
    int freq;
    struct Node* left;
    struct Node* right;
} Node;

void build_tree(Node** root, char symbols[], int freq[], int num_symbols) {
    int i;
    Node* left, *right, *new_node;

    *root = NULL;

    for (i = 0; i < num_symbols; i++) {
        if (!*root) {
            *root = (Node*)malloc(sizeof(Node));
            (*root)->symbol = symbols[i];
            (*root)->freq = freq[i];
            (*root)->left = NULL;
            (*root)->right = NULL;
        } else {
            new_node = *root;

            while (true) {
                if (new_node->symbol == symbols[i]) {
                    new_node->freq += freq[i];
                    break;
                }

                if (!new_node->freq) {
                    if (!new_node->left) {
                        new_node->left = (Node*)malloc(sizeof(Node));
                        new_node->left->symbol = symbols[i];
                        new_node->left->freq = freq[i];
                        new_node->left->left = NULL;
                        new_node->left->right = NULL;
                    }

                    new_node = new_node->left;
                } else {
                    new_node = new_node->right;
                }
            }
        }
    }
}

void huffman_encode(char input[], char output[], Node* root) {
    int i;
    Node* current = root;

    for (i = 0; input[i]; i++) {
        while (current->left)
            current = current->left;

        output[i] = current->symbol;

        if (input[i + 1]) {
            if (current->right)
                current = current->right;
            else
                current = current->left;
        }
    }
}

void rle_encode(char input[], char output[]) {
    int i = 0, count = 1;

    while (input[i]) {
        if (input[i] == input[i + 1]) {
            if (count > 1)
                output[i] = input[i];
            count++;
        } else {
            output[i] = input[i];
            if (count > 1) {
                output[++i] = count + '0';
                count = 1;
            }
        }
        i++;
    }
}

void compress(char input[], char output[]) {
    int num_symbols = 256;
    char symbols[256];
    int freq[256] = { 0 };
    int i;
    Node* root = NULL;

    for (i = 0; input[i]; i++)
        freq[(unsigned char)input[i]]++;

    build_tree(&root, symbols, freq, num_symbols);

    char encoded_symbols[strlen(input) + strlen(output) + 1];

    huffman_encode(input, encoded_symbols, root);
    rle_encode(encoded_symbols, output);

    free(root);
}

int main() {
    char input[] = "aaabbbbbcccddddeeeee";
    char output[strlen(input) + 1];

    compress(input, output);

    printf("Original: %s\n", input);
    printf("Compressed: %s\n", output);

    return 0;
}