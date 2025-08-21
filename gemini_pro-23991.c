//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: safe
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>

// Define a custom data structure to represent a node in a binary tree.
typedef struct node {
    int value;
    struct node *left;
    struct node *right;
} node_t;

// Define a custom data structure to represent a binary tree.
typedef struct tree {
    node_t *root;
} tree_t;

// Create a new binary tree.
tree_t *tree_create() {
    tree_t *tree = malloc(sizeof(tree_t));
    assert(tree != NULL);
    tree->root = NULL;
    return tree;
}

// Insert a new node with the given value into the binary tree.
void tree_insert(tree_t *tree, int value) {
    node_t *new_node = malloc(sizeof(node_t));
    assert(new_node != NULL);
    new_node->value = value;
    new_node->left = NULL;
    new_node->right = NULL;

    if (tree->root == NULL) {
        tree->root = new_node;
        return;
    }

    node_t *current_node = tree->root;
    while (1) {
        if (value < current_node->value) {
            if (current_node->left == NULL) {
                current_node->left = new_node;
                return;
            } else {
                current_node = current_node->left;
            }
        } else {
            if (current_node->right == NULL) {
                current_node->right = new_node;
                return;
            } else {
                current_node = current_node->right;
            }
        }
    }
}

// Search the binary tree for a node with the given value.
node_t *tree_search(tree_t *tree, int value) {
    node_t *current_node = tree->root;

    while (current_node != NULL) {
        if (value == current_node->value) {
            return current_node;
        } else if (value < current_node->value) {
            current_node = current_node->left;
        } else {
            current_node = current_node->right;
        }
    }

    return NULL;
}

// Free the memory allocated for the binary tree.
void tree_free(tree_t *tree) {
    if (tree->root != NULL) {
        tree_free(tree->root);
    }
    free(tree);
}

// Free the memory allocated for a node in the binary tree.
void node_free(node_t *node) {
    if (node->left != NULL) {
        node_free(node->left);
    }
    if (node->right != NULL) {
        node_free(node->right);
    }
    free(node);
}

// Print the binary tree in preorder traversal order.
void tree_print_preorder(tree_t *tree) {
    node_t *current_node = tree->root;
    if (current_node != NULL) {
        printf("%d ", current_node->value);
        tree_print_preorder(current_node->left);
        tree_print_preorder(current_node->right);
    }
}

// Print the binary tree in inorder traversal order.
void tree_print_inorder(tree_t *tree) {
    node_t *current_node = tree->root;
    if (current_node != NULL) {
        tree_print_inorder(current_node->left);
        printf("%d ", current_node->value);
        tree_print_inorder(current_node->right);
    }
}

// Print the binary tree in postorder traversal order.
void tree_print_postorder(tree_t *tree) {
    node_t *current_node = tree->root;
    if (current_node != NULL) {
        tree_print_postorder(current_node->left);
        tree_print_postorder(current_node->right);
        printf("%d ", current_node->value);
    }
}

// Example program to test the binary tree implementation.
int main() {
    tree_t *tree = tree_create();

    tree_insert(tree, 10);
    tree_insert(tree, 5);
    tree_insert(tree, 15);
    tree_insert(tree, 2);
    tree_insert(tree, 7);
    tree_insert(tree, 12);
    tree_insert(tree, 20);

    printf("Preorder traversal: ");
    tree_print_preorder(tree);
    printf("\n");

    printf("Inorder traversal: ");
    tree_print_inorder(tree);
    printf("\n");

    printf("Postorder traversal: ");
    tree_print_postorder(tree);
    printf("\n");

    node_t *node = tree_search(tree, 15);
    if (node != NULL) {
        printf("Found node with value 15\n");
    } else {
        printf("Node with value 15 not found\n");
    }

    tree_free(tree);

    return 0;
}