//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_TREE_SIZE 1024

typedef struct node {
    int value;
    int weight;
    struct node* left;
    struct node* right;
} node_t;

typedef struct tree {
    node_t* root;
    int size;
} tree_t;

void add_node(tree_t* tree, int value, int weight) {
    node_t* new_node = malloc(sizeof(node_t));
    new_node->value = value;
    new_node->weight = weight;
    new_node->left = NULL;
    new_node->right = NULL;
    tree->size++;
    if (tree->root == NULL) {
        tree->root = new_node;
        return;
    }
    node_t* current = tree->root;
    while (current != NULL) {
        if (current->weight > new_node->weight) {
            if (current->left == NULL) {
                current->left = new_node;
                return;
            }
            current = current->left;
        } else {
            if (current->right == NULL) {
                current->right = new_node;
                return;
            }
            current = current->right;
        }
    }
}

void print_tree(node_t* node) {
    if (node == NULL) {
        return;
    }
    print_tree(node->left);
    printf("%d ", node->value);
    print_tree(node->right);
}

void encode(char* input, int length, node_t* root) {
    int i;
    for (i = 0; i < length; i++) {
        node_t* current = root;
        while (current != NULL) {
            if (current->value == input[i]) {
                printf("%d", current->weight);
                current = NULL;
            } else if (current->left != NULL && current->left->value == input[i]) {
                current = current->left;
            } else if (current->right != NULL && current->right->value == input[i]) {
                current = current->right;
            } else {
                current = NULL;
            }
        }
    }
}

int main() {
    char input[] = "this is a test";
    int length = strlen(input);

    tree_t tree;
    tree.root = NULL;
    tree.size = 0;

    add_node(&tree, 'a', 4);
    add_node(&tree, 'b', 3);
    add_node(&tree, 'c', 2);
    add_node(&tree, 'd', 1);

    printf("Huffman tree:\n");
    print_tree(tree.root);

    printf("\nEncoded message: ");
    encode(input, length, tree.root);

    return 0;
}