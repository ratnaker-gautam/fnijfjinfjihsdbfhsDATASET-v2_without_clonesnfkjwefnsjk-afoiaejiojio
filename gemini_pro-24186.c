//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A node in a binary tree
struct node {
    int data;
    struct node *left;
    struct node *right;
};

// A binary search tree (BST)
struct bst {
    struct node *root;
};

// Create a new BST
struct bst *new_bst() {
    struct bst *tree = malloc(sizeof(struct bst));
    tree->root = NULL;
    return tree;
}

// Insert a new node into a BST
void insert(struct bst *tree, int data) {
    struct node *new_node = malloc(sizeof(struct node));
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;

    if (tree->root == NULL) {
        tree->root = new_node;
    } else {
        struct node *current = tree->root;
        while (1) {
            if (data < current->data) {
                if (current->left == NULL) {
                    current->left = new_node;
                    break;
                } else {
                    current = current->left;
                }
            } else {
                if (current->right == NULL) {
                    current->right = new_node;
                    break;
                } else {
                    current = current->right;
                }
            }
        }
    }
}

// Search for a node in a BST
struct node *search(struct bst *tree, int data) {
    struct node *current = tree->root;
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

// Delete a node from a BST
void delete(struct bst *tree, int data) {
    struct node *current = tree->root;
    struct node *parent = NULL;
    while (current != NULL) {
        if (data == current->data) {
            break;
        } else if (data < current->data) {
            parent = current;
            current = current->left;
        } else {
            parent = current;
            current = current->right;
        }
    }

    if (current == NULL) {
        return;
    }

    if (current->left == NULL && current->right == NULL) {
        if (parent == NULL) {
            tree->root = NULL;
        } else if (parent->left == current) {
            parent->left = NULL;
        } else {
            parent->right = NULL;
        }
    } else if (current->left == NULL) {
        if (parent == NULL) {
            tree->root = current->right;
        } else if (parent->left == current) {
            parent->left = current->right;
        } else {
            parent->right = current->right;
        }
    } else if (current->right == NULL) {
        if (parent == NULL) {
            tree->root = current->left;
        } else if (parent->left == current) {
            parent->left = current->left;
        } else {
            parent->right = current->left;
        }
    } else {
        struct node *successor = current->right;
        struct node *successor_parent = current;
        while (successor->left != NULL) {
            successor_parent = successor;
            successor = successor->left;
        }

        current->data = successor->data;

        if (successor_parent == current) {
            successor_parent->right = successor->right;
        } else {
            successor_parent->left = successor->right;
        }
    }

    free(current);
}

// Print a BST in preorder
void preorder(struct bst *tree) {
    struct node *current = tree->root;
    if (current == NULL) {
        return;
    }

    printf("%d ", current->data);
    preorder(tree->root->left);
    preorder(tree->root->right);
}

// Print a BST in inorder
void inorder(struct bst *tree) {
    struct node *current = tree->root;
    if (current == NULL) {
        return;
    }

    inorder(tree->root->left);
    printf("%d ", current->data);
    inorder(tree->root->right);
}

// Print a BST in postorder
void postorder(struct bst *tree) {
    struct node *current = tree->root;
    if (current == NULL) {
        return;
    }

    postorder(tree->root->left);
    postorder(tree->root->right);
    printf("%d ", current->data);
}

// Free the memory allocated by a BST
void free_bst(struct bst *tree) {
    struct node *current = tree->root;
    if (current == NULL) {
        return;
    }

    free_bst(tree->root->left);
    free_bst(tree->root->right);
    free(current);
}

// Main function
int main() {
    // Create a new BST
    struct bst *tree = new_bst();

    // Insert some data into the BST
    insert(tree, 10);
    insert(tree, 5);
    insert(tree, 15);
    insert(tree, 2);
    insert(tree, 7);
    insert(tree, 12);
    insert(tree, 20);

    // Print the BST in preorder
    printf("Preorder: ");
    preorder(tree);
    printf("\n");

    // Print the BST in inorder
    printf("Inorder: ");
    inorder(tree);
    printf("\n");

    // Print the BST in postorder
    printf("Postorder: ");
    postorder(tree);
    printf("\n");

    // Search for a node in the BST
    struct node *node = search(tree, 12);
    if (node != NULL) {
        printf("Found node with data %d\n", node->data);
    } else {
        printf("Node not found\n");
    }

    // Delete a node from the BST
    delete(tree, 15);

    // Print the BST in preorder
    printf("Preorder after deletion: ");
    preorder(tree);
    printf("\n");

    // Free the memory allocated by the BST
    free_bst(tree);

    return 0;
}