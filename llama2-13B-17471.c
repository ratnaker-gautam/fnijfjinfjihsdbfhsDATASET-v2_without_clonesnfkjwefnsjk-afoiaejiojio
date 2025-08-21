//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare a struct to represent a node in the binary tree
struct Node {
    int data;
    struct Node *left, *right;
};

// Declare a function to create a new node with given data
struct Node* newNode(int data) {
    struct Node* node = malloc(sizeof(struct Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Declare a function to insert a node into the binary tree
struct Node* insertNode(struct Node* root, int data) {
    if (root == NULL) {
        return newNode(data);
    }

    if (data <= root->data) {
        if (root->left == NULL) {
            root->left = newNode(data);
        } else {
            insertNode(root->left, data);
        }
    } else {
        if (root->right == NULL) {
            root->right = newNode(data);
        } else {
            insertNode(root->right, data);
        }
    }

    return root;
}

// Declare a function to traverse the binary tree
void traverse(struct Node* root) {
    if (root != NULL) {
        traverse(root->left);
        printf("%d ", root->data);
        traverse(root->right);
    }
}

int main() {
    struct Node* root = NULL;

    // Insert nodes into the binary tree
    root = insertNode(root, 1);
    root = insertNode(root, 2);
    root = insertNode(root, 3);
    root = insertNode(root, 4);
    root = insertNode(root, 5);

    // Traverse the binary tree
    traverse(root);

    return 0;
}