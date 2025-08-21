//Code Llama-13B DATASET v1.0 Category: Binary search trees ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the node structure for the binary search tree
typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} node_t;

// Define the binary search tree structure
typedef struct {
    node_t *root;
    int size;
} bst_t;

// Function to create a new node
node_t *create_node(int data) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Function to insert a node into the binary search tree
void insert_node(bst_t *bst, int data) {
    node_t *new_node = create_node(data);
    if (bst->root == NULL) {
        bst->root = new_node;
        bst->size++;
        return;
    }
    node_t *current = bst->root;
    while (current != NULL) {
        if (data < current->data) {
            if (current->left == NULL) {
                current->left = new_node;
                bst->size++;
                return;
            }
            current = current->left;
        } else if (data > current->data) {
            if (current->right == NULL) {
                current->right = new_node;
                bst->size++;
                return;
            }
            current = current->right;
        }
    }
}

// Function to find a node in the binary search tree
node_t *find_node(bst_t *bst, int data) {
    node_t *current = bst->root;
    while (current != NULL) {
        if (data == current->data) {
            return current;
        } else if (data < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return NULL;
}

// Function to delete a node from the binary search tree
void delete_node(bst_t *bst, int data) {
    node_t *current = bst->root;
    node_t *parent = NULL;
    while (current != NULL) {
        if (data == current->data) {
            if (current->left == NULL && current->right == NULL) {
                // Leaf node
                if (parent == NULL) {
                    bst->root = NULL;
                } else if (parent->left == current) {
                    parent->left = NULL;
                } else {
                    parent->right = NULL;
                }
                free(current);
                bst->size--;
                return;
            } else if (current->left == NULL) {
                // No left child
                if (parent == NULL) {
                    bst->root = current->right;
                } else if (parent->left == current) {
                    parent->left = current->right;
                } else {
                    parent->right = current->right;
                }
                free(current);
                bst->size--;
                return;
            } else if (current->right == NULL) {
                // No right child
                if (parent == NULL) {
                    bst->root = current->left;
                } else if (parent->left == current) {
                    parent->left = current->left;
                } else {
                    parent->right = current->left;
                }
                free(current);
                bst->size--;
                return;
            } else {
                // Two children
                node_t *successor = current->right;
                while (successor->left != NULL) {
                    successor = successor->left;
                }
                current->data = successor->data;
                delete_node(bst, successor->data);
                return;
            }
        }
        parent = current;
        if (data < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
}

// Function to print the binary search tree
void print_bst(bst_t *bst) {
    print_bst_helper(bst->root, 0);
}

// Helper function to print the binary search tree
void print_bst_helper(node_t *node, int depth) {
    if (node == NULL) {
        return;
    }
    print_bst_helper(node->left, depth + 1);
    for (int i = 0; i < depth; i++) {
        printf(" ");
    }
    printf("%d\n", node->data);
    print_bst_helper(node->right, depth + 1);
}

int main() {
    bst_t bst;
    bst.root = NULL;
    bst.size = 0;

    // Insert some nodes into the binary search tree
    insert_node(&bst, 5);
    insert_node(&bst, 3);
    insert_node(&bst, 7);
    insert_node(&bst, 2);
    insert_node(&bst, 4);
    insert_node(&bst, 6);
    insert_node(&bst, 8);

    // Find a node in the binary search tree
    node_t *node = find_node(&bst, 7);
    if (node != NULL) {
        printf("Found node with value %d\n", node->data);
    } else {
        printf("Node not found\n");
    }

    // Delete a node from the binary search tree
    delete_node(&bst, 3);
    print_bst(&bst);

    return 0;
}