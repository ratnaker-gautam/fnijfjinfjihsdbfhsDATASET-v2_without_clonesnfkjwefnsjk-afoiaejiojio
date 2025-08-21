//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_SIZE 10000

typedef struct node {
    int freq;
    char ch;
    struct node *left;
    struct node *right;
} node;

node* get_node(char ch, int freq) {
    node *new_node = malloc(sizeof(node));
    new_node->ch = ch;
    new_node->freq = freq;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

node* merge_nodes(node *a, node *b) {
    node *new_node = NULL;
    if (a->freq > b->freq) {
        new_node = a;
        new_node->left = merge_nodes(a->left, b);
        new_node->right = merge_nodes(a->right, b);
    } else {
        new_node = b;
        new_node->left = merge_nodes(a, b->left);
        new_node->right = merge_nodes(a, b->right);
    }
    return new_node;
}

node* build_huffman_tree(int freq_array[], int size) {
    node *root = NULL;
    for (int i = 0; i < size; i++) {
        node *new_node = get_node(freq_array[i], freq_array[i]);
        if (root == NULL) {
            root = new_node;
        } else {
            node *curr = root;
            while (curr!= NULL) {
                if (curr->freq > new_node->freq) {
                    if (curr->right == NULL) {
                        curr->right = new_node;
                        break;
                    } else {
                        curr = curr->right;
                    }
                } else {
                    if (curr->left == NULL) {
                        curr->left = new_node;
                        break;
                    } else {
                        curr = curr->left;
                    }
                }
            }
        }
    }
    return root;
}

char* compress(char* data, int size) {
    node *root = build_huffman_tree(malloc(size), size);
    node *curr = root;
    int code_length[256];
    int i = 0;
    int code_len = 0;
    char compressed_data[size];
    int j = 0;
    for (int k = 0; k < size; k++) {
        int index = data[k];
        code_length[index] = code_len;
        while (curr->freq!= 0 && curr->ch!= index) {
            if (index < curr->ch) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
            code_len++;
        }
        curr = curr->left;
    }
    int left_count = 0;
    int right_count = 0;
    char *compressed_str = compressed_data;
    for (int k = 0; k < size; k++) {
        int index = data[k];
        if (code_length[index] == code_len) {
            if (left_count == right_count) {
                compressed_str[j++] = '0';
            } else if (left_count > right_count) {
                compressed_str[j++] = '1';
                right_count++;
            } else {
                compressed_str[j++] = '0';
                left_count++;
            }
        } else {
            compressed_str[j++] = index;
        }
    }
    return compressed_str;
}

int main() {
    char input_str[] = "this is a test string";
    int input_str_size = strlen(input_str);
    char *compressed_str = compress(input_str, input_str_size);
    printf("Original String: %s\n", input_str);
    printf("Compressed String: %s\n", compressed_str);
    free(compressed_str);
    return 0;
}