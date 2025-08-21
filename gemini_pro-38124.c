//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 256

typedef struct node {
    char data;
    int freq;
    struct node *left;
    struct node *right;
} node;

node *create_node(char data, int freq) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->freq = freq;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

node *insert_node(node *root, node *new_node) {
    if (root == NULL) {
        root = new_node;
    } else if (new_node->freq < root->freq) {
        root->left = insert_node(root->left, new_node);
    } else {
        root->right = insert_node(root->right, new_node);
    }
    return root;
}

void create_huffman_tree(node **root, char *data, int *freq, int size) {
    for (int i = 0; i < size; i++) {
        *root = insert_node(*root, create_node(data[i], freq[i]));
    }
}

void print_huffman_tree(node *root, char *code) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: %s\n", root->data, code);
    } else {
        print_huffman_tree(root->left, strcat(code, "0"));
        print_huffman_tree(root->right, strcat(code, "1"));
    }
}

char *encode_huffman(char *data, int *freq, int size) {
    node *root = NULL;
    create_huffman_tree(&root, data, freq, size);
    char *code = (char *)malloc(MAX_SIZE);
    print_huffman_tree(root, code);
    return code;
}

char *decode_huffman(char *data, char *code, int size) {
    node *root = NULL;
    char *decoded_data = (char *)malloc(MAX_SIZE);
    int i = 0;
    node *current_node = root;
    while (i < size) {
        if (code[i] == '0') {
            current_node = current_node->left;
        } else {
            current_node = current_node->right;
        }
        if (current_node->left == NULL && current_node->right == NULL) {
            decoded_data[strlen(decoded_data)] = current_node->data;
            current_node = root;
        }
        i++;
    }
    return decoded_data;
}

int main() {
    char *data = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int freq[] = {5, 9, 12, 13, 16, 4, 11, 2, 3, 7, 20, 1, 14, 10, 17, 15, 18, 19, 6, 8, 21, 22, 23, 24, 25, 26};
    int size = strlen(data);
    char *encoded_data = encode_huffman(data, freq, size);
    printf("Encoded Data: %s\n", encoded_data);
    char *decoded_data = decode_huffman(data, encoded_data, size);
    printf("Decoded Data: %s\n", decoded_data);
    return 0;
}