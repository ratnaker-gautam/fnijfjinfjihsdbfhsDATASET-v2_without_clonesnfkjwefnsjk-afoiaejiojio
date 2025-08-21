//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a node in the binary search tree
struct BSTNode {
    int key;
    struct BSTNode *left, *right;
};

// Function to create a new node with a given key
struct BSTNode* newNode(int key) {
    struct BSTNode* node = malloc(sizeof(struct BSTNode));
    node->key = key;
    node->left = node->right = NULL;
    return node;
}

// Function to insert a new node into the binary search tree
void insert(struct BSTNode** root, int key) {
    // If the root is NULL, create a new node with the given key
    if (*root == NULL) {
        *root = newNode(key);
        return;
    }

    // If the key is less than the root node's key, insert to the left
    if (key < (*root)->key) {
        if ((*root)->left == NULL) {
            (*root)->left = newNode(key);
        } else {
            insert((*root)->left, key);
        }
    } else {
        // If the key is greater than the root node's key, insert to the right
        if ((*root)->right == NULL) {
            (*root)->right = newNode(key);
        } else {
            insert((*root)->right, key);
        }
    }
}

// Function to delete a node from the binary search tree
void delete(struct BSTNode** root, int key) {
    // If the root is NULL, do nothing
    if (*root == NULL) {
        return;
    }

    // If the key to be deleted is less than the root node's key, delete from the left
    if (key < (*root)->key) {
        if ((*root)->left == NULL) {
            // If the left subtree is empty, just remove the node
            free(*root);
            *root = NULL;
        } else {
            // Find the smallest node in the right subtree and replace it with the node to be deleted
            struct BSTNode* minNode = (*root)->right;
            while (minNode->left != NULL) {
                minNode = minNode->left;
            }
            minNode->right = (*root)->left;
            (*root)->left = NULL;
            free(*root);
            *root = minNode;
        }
    } else {
        // If the key to be deleted is greater than the root node's key, delete from the right
        if ((*root)->right == NULL) {
            // If the right subtree is empty, just remove the node
            free(*root);
            *root = NULL;
        } else {
            // Find the largest node in the left subtree and replace it with the node to be deleted
            struct BSTNode* maxNode = (*root)->left;
            while (maxNode->right != NULL) {
                maxNode = maxNode->right;
            }
            maxNode->left = (*root)->right;
            (*root)->right = NULL;
            free(*root);
            *root = maxNode;
        }
    }
}

// Function to traverse the binary search tree
void traverse(struct BSTNode* root) {
    // If the root is NULL, do nothing
    if (root == NULL) {
        return;
    }

    // Traverse the left subtree
    traverse(root->left);

    // Print the root node's key
    printf("%d ", root->key);

    // Traverse the right subtree
    traverse(root->right);
}

int main() {
    // Create a new binary search tree
    struct BSTNode* root = NULL;

    // Insert some nodes into the tree
    insert(&root, 5);
    insert(&root, 2);
    insert(&root, 8);
    insert(&root, 3);
    insert(&root, 1);
    insert(&root, 6);

    // Print the tree
    traverse(root);

    // Delete some nodes from the tree
    delete(&root, 3);
    delete(&root, 1);

    // Print the tree again
    traverse(root);

    return 0;
}