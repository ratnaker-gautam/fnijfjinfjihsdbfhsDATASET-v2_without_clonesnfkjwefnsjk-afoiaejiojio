//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Node: Guardian of every tree element
typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} Node;

// BST: Conductor of the tree symphony
typedef struct bst {
    Node *root;
} BST;

// Insert: The magician who orchestrates data's journey within the tree
void insert(BST *tree, int data) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Memory's shy! Tree growth halted.\n");
        return;
    }

    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;

    if (tree->root == NULL) {
        tree->root = new_node;
        return;
    }

    Node *current = tree->root;
    while (1) {
        if (data < current->data) {
            if (current->left == NULL) {
                current->left = new_node;
                break;
            } else {
                current = current->left;
            }
        } else if (data > current->data) {
            if (current->right == NULL) {
                current->right = new_node;
                break;
            } else {
                current = current->right;
            }
        } else {
            printf("Duplicate data! Tree's integrity preserved.\n");
            free(new_node);
            break;
        }
    }
}

// Preorder: An eager explorer, traversing every node and its children
void preorder(Node *node) {
    if (node == NULL) {
        return;
    }

    printf("%d ", node->data);
    preorder(node->left);
    preorder(node->right);
}

// Inorder: A disciplined wanderer, visiting nodes in ascending order
void inorder(Node *node) {
    if (node == NULL) {
        return;
    }

    inorder(node->left);
    printf("%d ", node->data);
    inorder(node->right);
}

// Postorder: A meticulous observer, examining nodes after exploring their children
void postorder(Node *node) {
    if (node == NULL) {
        return;
    }

    postorder(node->left);
    postorder(node->right);
    printf("%d ", node->data);
}

// Search: A detective on the hunt for specific data within the tree
Node *search(BST *tree, int data) {
    Node *current = tree->root;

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

// Delete: A pruning master, removing specific data from the tree while preserving its harmony
void delete(BST *tree, int data) {
    Node *current = tree->root;
    Node *parent = NULL;

    // Dive deep into the tree, following the data trail
    while (current != NULL && current->data != data) {
        parent = current;
        if (data < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    // If the data is not found, the tree remains untouched
    if (current == NULL) {
        return;
    }

    // Case 1: No children. Easy pruning!
    if (current->left == NULL && current->right == NULL) {
        if (parent == NULL) {
            tree->root = NULL;
        } else if (parent->left == current) {
            parent->left = NULL;
        } else {
            parent->right = NULL;
        }
        free(current);
        return;
    }

    // Case 2: One child. Simple substitution!
    if (current->left == NULL) {
        if (parent == NULL) {
            tree->root = current->right;
        } else if (parent->left == current) {
            parent->left = current->right;
        } else {
            parent->right = current->right;
        }
        free(current);
        return;
    } else if (current->right == NULL) {
        if (parent == NULL) {
            tree->root = current->left;
        } else if (parent->left == current) {
            parent->left = current->left;
        } else {
            parent->right = current->left;
        }
        free(current);
        return;
    }

    // Case 3: Two children. Find and replace with successor!
    Node *successor = current->right;
    Node *successor_parent = current;

    while (successor->left != NULL) {
        successor_parent = successor;
        successor = successor->left;
    }

    current->data = successor->data;

    if (successor_parent->left == successor) {
        successor_parent->left = successor->right;
    } else {
        successor_parent->right = successor->right;
    }

    free(successor);
}

// Main: The grand conductor, orchestrating the tree's captivating performance
int main() {
    printf("Welcome to the Binary Search Tree Extravaganza!\n");

    BST tree;
    tree.root = NULL;

    // Let's sprinkle some data onto our tree
    int data[] = {50, 30, 20, 40, 70, 60, 80, 10, 15, 25, 35, 45, 55, 65, 75, 85};
    for (int i = 0; i < 16; i++) {
        insert(&tree, data[i]);
    }

    // Preorder: Eagerly unveiling the tree's structure
    printf("Preorder traversal: ");
    preorder(tree.root);
    printf("\n");

    // Inorder: Disciplined exploration, revealing data in ascending order
    printf("Inorder traversal: ");
    inorder(tree.root);
    printf("\n");

    // Postorder: Meticulous inspection, examining nodes after their children
    printf("Postorder traversal: ");
    postorder(tree.root);
    printf("\n");

    // Search: A detective's quest for specific data
    int search_value = 65;
    Node *found = search(&tree, search_value);
    if (found != NULL) {
        printf("Found %d in the tree!\n", found->data);
    } else {
        printf("%d not found in the tree.\n", search_value);
    }

    // Delete: Pruning masterfully, preserving the tree's harmony
    int delete_value = 30;
    delete(&tree, delete_value);
    printf("Deleted %d from the tree.\n", delete_value);

    // Inorder: Rechecking the tree's order after deletion
    printf("Inorder traversal after deletion: ");
    inorder(tree.root);
    printf("\n");

    // Encore: Encore! A final glimpse into the tree's enchanting order
    printf("Preorder traversal: ");
    preorder(tree.root);
    printf("\n");

    return 0;
}