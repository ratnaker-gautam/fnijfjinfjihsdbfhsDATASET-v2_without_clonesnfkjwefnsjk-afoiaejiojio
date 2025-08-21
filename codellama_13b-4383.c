//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_CODE_LENGTH 32

typedef struct HuffmanNode {
    unsigned char symbol;
    unsigned char code[MAX_CODE_LENGTH];
    unsigned int code_length;
    struct HuffmanNode *left;
    struct HuffmanNode *right;
} HuffmanNode;

HuffmanNode* build_huffman_tree(unsigned char* symbols, unsigned int num_symbols) {
    HuffmanNode* nodes[num_symbols];
    for (int i = 0; i < num_symbols; i++) {
        nodes[i] = (HuffmanNode*)malloc(sizeof(HuffmanNode));
        nodes[i]->symbol = symbols[i];
        nodes[i]->code_length = 0;
        nodes[i]->left = NULL;
        nodes[i]->right = NULL;
    }

    for (int i = 0; i < num_symbols; i++) {
        for (int j = 0; j < num_symbols; j++) {
            if (nodes[i]->symbol > nodes[j]->symbol) {
                HuffmanNode* tmp = nodes[i];
                nodes[i] = nodes[j];
                nodes[j] = tmp;
            }
        }
    }

    HuffmanNode* root = nodes[0];
    for (int i = 1; i < num_symbols; i++) {
        HuffmanNode* node = nodes[i];
        HuffmanNode* parent = root;
        while (parent->left != NULL) {
            if (parent->left->symbol > node->symbol) {
                parent = parent->left;
            } else {
                parent = parent->right;
            }
        }
        if (parent->symbol > node->symbol) {
            parent->left = node;
        } else {
            parent->right = node;
        }
    }

    return root;
}

void encode_huffman(HuffmanNode* root, unsigned char* input, unsigned int num_input, unsigned char* output) {
    unsigned int output_index = 0;
    for (int i = 0; i < num_input; i++) {
        HuffmanNode* node = root;
        while (node->left != NULL || node->right != NULL) {
            if (node->left == NULL) {
                output[output_index++] = 1;
                node = node->right;
            } else if (node->right == NULL) {
                output[output_index++] = 0;
                node = node->left;
            } else {
                if (input[i] > node->left->symbol) {
                    output[output_index++] = 1;
                    node = node->right;
                } else {
                    output[output_index++] = 0;
                    node = node->left;
                }
            }
        }
    }
}

void decode_huffman(HuffmanNode* root, unsigned char* input, unsigned int num_input, unsigned char* output) {
    unsigned int input_index = 0;
    for (int i = 0; i < num_input; i++) {
        HuffmanNode* node = root;
        while (node->left != NULL || node->right != NULL) {
            if (node->left == NULL) {
                node = node->right;
            } else if (node->right == NULL) {
                node = node->left;
            } else {
                if (input[input_index++] == 1) {
                    node = node->right;
                } else {
                    node = node->left;
                }
            }
        }
        output[i] = node->symbol;
    }
}

int main() {
    unsigned char input[] = "Hello, world!";
    unsigned int num_input = strlen(input);
    unsigned char output[MAX_CODE_LENGTH * num_input];

    HuffmanNode* root = build_huffman_tree(input, num_input);
    encode_huffman(root, input, num_input, output);
    decode_huffman(root, output, MAX_CODE_LENGTH * num_input, input);

    printf("Original string: %s\n", input);
    printf("Encoded string: ");
    for (int i = 0; i < MAX_CODE_LENGTH * num_input; i++) {
        printf("%d", output[i]);
    }
    printf("\n");
    printf("Decoded string: %s\n", input);

    return 0;
}