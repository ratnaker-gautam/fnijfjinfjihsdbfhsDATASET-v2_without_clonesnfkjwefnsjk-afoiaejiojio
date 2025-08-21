//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE_SIZE 1024
#define MAX_TREE_SIZE 1024 * 1024

typedef struct node {
    int data;
    struct node *left, *right;
} node_t;

typedef struct tree {
    node_t *root;
} tree_t;

node_t* new_node(int data) {
    node_t* node = (node_t*) malloc(sizeof(node_t));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insert_node(tree_t* tree, int data) {
    if (tree->root == NULL) {
        tree->root = new_node(data);
    } else {
        if (data < tree->root->data) {
            tree->root->left = new_node(data);
        } else {
            tree->root->right = new_node(data);
        }
    }
}

void print_tree(tree_t* tree) {
    if (tree->root != NULL) {
        print_node(tree->root);
        print_tree(tree->root->left);
        print_tree(tree->root->right);
    }
}

void print_node(node_t* node) {
    printf("%d ", node->data);
    if (node->left != NULL) {
        print_node(node->left);
    }
    if (node->right != NULL) {
        print_node(node->right);
    }
}

int main() {
    tree_t* tree = (tree_t*) malloc(sizeof(tree_t));
    insert_node(tree, 5);
    insert_node(tree, 2);
    insert_node(tree, 8);
    insert_node(tree, 3);
    insert_node(tree, 1);
    insert_node(tree, 6);
    print_tree(tree);
    return 0;
}