//Code Llama-13B DATASET v1.0 Category: Binary search trees ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the node structure for the binary search tree
typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

// Define the binary search tree structure
typedef struct BinarySearchTree {
    Node *root;
    int size;
} BinarySearchTree;

// Function to create a new binary search tree
BinarySearchTree* createBinarySearchTree() {
    BinarySearchTree *tree = malloc(sizeof(BinarySearchTree));
    tree->root = NULL;
    tree->size = 0;
    return tree;
}

// Function to insert a new node into the binary search tree
void insert(BinarySearchTree *tree, int data) {
    Node *node = malloc(sizeof(Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;

    if (tree->root == NULL) {
        tree->root = node;
    } else {
        Node *current = tree->root;
        while (true) {
            if (data < current->data) {
                if (current->left == NULL) {
                    current->left = node;
                    break;
                } else {
                    current = current->left;
                }
            } else {
                if (current->right == NULL) {
                    current->right = node;
                    break;
                } else {
                    current = current->right;
                }
            }
        }
    }
    tree->size++;
}

// Function to search for a node in the binary search tree
bool search(BinarySearchTree *tree, int data) {
    if (tree->root == NULL) {
        return false;
    }

    Node *current = tree->root;
    while (current != NULL) {
        if (data == current->data) {
            return true;
        } else if (data < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return false;
}

// Function to delete a node from the binary search tree
void delete(BinarySearchTree *tree, int data) {
    if (tree->root == NULL) {
        return;
    }

    Node *current = tree->root;
    Node *parent = NULL;
    while (current != NULL) {
        if (data == current->data) {
            if (current->left == NULL && current->right == NULL) {
                if (parent == NULL) {
                    tree->root = NULL;
                } else if (parent->left == current) {
                    parent->left = NULL;
                } else {
                    parent->right = NULL;
                }
            } else if (current->left != NULL && current->right == NULL) {
                if (parent == NULL) {
                    tree->root = current->left;
                } else if (parent->left == current) {
                    parent->left = current->left;
                } else {
                    parent->right = current->left;
                }
            } else if (current->left == NULL && current->right != NULL) {
                if (parent == NULL) {
                    tree->root = current->right;
                } else if (parent->left == current) {
                    parent->left = current->right;
                } else {
                    parent->right = current->right;
                }
            } else {
                Node *successor = current->right;
                while (successor->left != NULL) {
                    successor = successor->left;
                }
                current->data = successor->data;
                if (successor->right == NULL) {
                    if (parent == NULL) {
                        tree->root = NULL;
                    } else if (parent->left == current) {
                        parent->left = NULL;
                    } else {
                        parent->right = NULL;
                    }
                } else {
                    if (parent == NULL) {
                        tree->root = successor->right;
                    } else if (parent->left == current) {
                        parent->left = successor->right;
                    } else {
                        parent->right = successor->right;
                    }
                }
            }
            tree->size--;
            return;
        } else if (data < current->data) {
            parent = current;
            current = current->left;
        } else {
            parent = current;
            current = current->right;
        }
    }
}

// Function to print the binary search tree
void print(BinarySearchTree *tree) {
    if (tree->root == NULL) {
        printf("Empty binary search tree\n");
        return;
    }

    printf("Binary search tree: ");
    printHelper(tree->root);
    printf("\n");
}

// Helper function to print the binary search tree
void printHelper(Node *node) {
    if (node == NULL) {
        return;
    }

    printHelper(node->left);
    printf("%d ", node->data);
    printHelper(node->right);
}

int main() {
    // Create a new binary search tree
    BinarySearchTree *tree = createBinarySearchTree();

    // Insert some nodes into the binary search tree
    insert(tree, 5);
    insert(tree, 3);
    insert(tree, 2);
    insert(tree, 4);
    insert(tree, 1);

    // Search for a node in the binary search tree
    bool found = search(tree, 4);
    printf("Found %d in the binary search tree\n", found);

    // Delete a node from the binary search tree
    delete(tree, 4);

    // Print the binary search tree
    print(tree);

    // Free the memory allocated for the binary search tree
    free(tree);

    return 0;
}