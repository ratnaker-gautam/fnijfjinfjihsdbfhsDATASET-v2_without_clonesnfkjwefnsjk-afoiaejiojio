//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char character;
    int frequency;
    struct node *left;
    struct node *right;
} node;

node *create_node(char character, int frequency) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->character = character;
    new_node->frequency = frequency;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

node *insert_node(node *root, node *new_node) {
    if (root == NULL) {
        root = new_node;
    } else if (new_node->frequency < root->frequency) {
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
    printf("%c: %d\n", root->character, root->frequency);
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

node *build_tree(char *string) {
    int frequencies[256] = {0};
    for (int i = 0; i < strlen(string); i++) {
        frequencies[string[i]]++;
    }
    node *root = NULL;
    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) {
            node *new_node = create_node(i, frequencies[i]);
            root = insert_node(root, new_node);
        }
    }
    return root;
}

void encode(node *root, char *string, char **encoded_string) {
    if (root == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        **encoded_string = root->character;
        (*encoded_string)++;
        return;
    }
    for (int i = 0; i < strlen(string); i++) {
        if (string[i] == root->character) {
            encode(root->left, string + i + 1, encoded_string);
        } else {
            encode(root->right, string + i + 1, encoded_string);
        }
    }
}

void decode(node *root, char *encoded_string, char **decoded_string) {
    if (root == NULL) {
        return;
    }
    if (root->left == NULL && root->right == NULL) {
        **decoded_string = root->character;
        (*decoded_string)++;
        return;
    }
    for (int i = 0; i < strlen(encoded_string); i++) {
        if (encoded_string[i] == '0') {
            decode(root->left, encoded_string + i + 1, decoded_string);
        } else {
            decode(root->right, encoded_string + i + 1, decoded_string);
        }
    }
}

int main() {
    char *string = "Hello world";
    node *root = build_tree(string);
    char *encoded_string = malloc(strlen(string) * 8 + 1);
    encode(root, string, &encoded_string);
    printf("Encoded string: %s\n", encoded_string);
    char *decoded_string = malloc(strlen(string) + 1);
    decode(root, encoded_string, &decoded_string);
    printf("Decoded string: %s\n", decoded_string);
    free_tree(root);
    free(encoded_string);
    free(decoded_string);
    return 0;
}