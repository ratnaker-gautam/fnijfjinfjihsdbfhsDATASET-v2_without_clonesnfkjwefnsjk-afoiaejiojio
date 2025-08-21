//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: grateful
// Compression Algorithm: Huffman Coding

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char data;
    int frequency;
    struct node* left;
    struct node* right;
} node;

node* create_node(char data, int frequency) {
    node* new_node = (node*)malloc(sizeof(node));
    new_node->data = data;
    new_node->frequency = frequency;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

void build_huffman_tree(node** root, int size) {
    while (size > 1) {
        node* left = NULL;
        node* right = NULL;
        int left_frequency = 0;
        int right_frequency = 0;
        for (int i = 0; i < size; i++) {
            if (root[i]->frequency < left_frequency || left == NULL) {
                left = root[i];
                left_frequency = root[i]->frequency;
            }
            if (root[i]->frequency < right_frequency || right == NULL) {
                right = root[i];
                right_frequency = root[i]->frequency;
            }
        }
        node* new_node = create_node('\0', left_frequency + right_frequency);
        new_node->left = left;
        new_node->right = right;
        root[0] = new_node;
        size--;
    }
}

void huffman_encode(node* root, char* data, int* code) {
    int length = strlen(data);
    for (int i = 0; i < length; i++) {
        node* current = root;
        while (current->data != data[i]) {
            if (data[i] < current->data) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        code[i] = current->frequency;
    }
}

void huffman_decode(node* root, int* code, char* data) {
    int length = strlen(code);
    for (int i = 0; i < length; i++) {
        node* current = root;
        while (current->frequency != code[i]) {
            if (code[i] < current->frequency) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        data[i] = current->data;
    }
}

int main() {
    char data[] = "Hello World!";
    int code[strlen(data)];
    node* root = NULL;
    int size = 0;
    for (int i = 0; i < strlen(data); i++) {
        node* new_node = create_node(data[i], 1);
        root = new_node;
        size++;
    }
    build_huffman_tree(&root, size);
    huffman_encode(root, data, code);
    huffman_decode(root, code, data);
    printf("Original Data: %s\n", data);
    printf("Compressed Data: ");
    for (int i = 0; i < strlen(data); i++) {
        printf("%d ", code[i]);
    }
    printf("\n");
    printf("Decompressed Data: %s\n", data);
    return 0;
}