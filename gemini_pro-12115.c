//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char c;
    int freq;
    struct node *left;
    struct node *right;
} node;

node *create_node(char c, int freq) {
    node *new_node = malloc(sizeof(node));
    new_node->c = c;
    new_node->freq = freq;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

node *insert_node(node *root, node *new_node) {
    if (root == NULL) {
        return new_node;
    }
    if (new_node->freq < root->freq) {
        root->left = insert_node(root->left, new_node);
    } else {
        root->right = insert_node(root->right, new_node);
    }
    return root;
}

void print_tree(node *root) {
    if (root == NULL) {
        return;
    }
    printf("%c: %d\n", root->c, root->freq);
    print_tree(root->left);
    print_tree(root->right);
}

void free_tree(node *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

node *build_tree(char *str) {
    int freq[256] = {0};
    for (int i = 0; str[i] != '\0'; i++) {
        freq[str[i]]++;
    }
    node *root = NULL;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            node *new_node = create_node(i, freq[i]);
            root = insert_node(root, new_node);
        }
    }
    return root;
}

void encode(node *root, char *str, char *encoded_str) {
    if (root == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        for (int i = 0; str[i] != '\0'; i++) {
            if (str[i] == root->c) {
                strcat(encoded_str, "1");
            } else {
                strcat(encoded_str, "0");
            }
        }
        return;
    }
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == root->c) {
            strcat(encoded_str, "1");
            encode(root->left, str, encoded_str);
        } else {
            strcat(encoded_str, "0");
            encode(root->right, str, encoded_str);
        }
    }
}

void decode(node *root, char *encoded_str, char *decoded_str) {
    if (root == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        for (int i = 0; encoded_str[i] != '\0'; i++) {
            if (encoded_str[i] == '1') {
                decoded_str[i] = root->c;
            }
        }
        return;
    }
    for (int i = 0; encoded_str[i] != '\0'; i++) {
        if (encoded_str[i] == '1') {
            decode(root->left, encoded_str, decoded_str);
        } else {
            decode(root->right, encoded_str, decoded_str);
        }
    }
}

int main() {
    char str[] = "Hello, world!";
    node *root = build_tree(str);
    char encoded_str[1024] = "";
    encode(root, str, encoded_str);
    printf("Encoded string: %s\n", encoded_str);
    char decoded_str[1024] = "";
    decode(root, encoded_str, decoded_str);
    printf("Decoded string: %s\n", decoded_str);
    free_tree(root);
    return 0;
}