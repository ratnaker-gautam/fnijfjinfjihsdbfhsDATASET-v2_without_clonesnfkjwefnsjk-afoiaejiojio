//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Define a binary tree node structure
struct node {
    int data;
    struct node* left;
    struct node* right;
};

// Function to search a binary tree recursively
struct node* search(struct node* node, int key) {
    // If the node is NULL, the tree is empty
    if (node == NULL) {
        return NULL;
    }

    // If the key is equal to the node's key, return the node
    if (node->data == key) {
        return node;
    }

    // If the key is less than the node's key, search in the left subtree
    else if (node->left != NULL && node->left->data < key) {
        return search(node->left, key);
    }

    // Otherwise, search in the right subtree
    else {
        return search(node->right, key);
    }
}

int main() {
    // Create a binary tree
    struct node* root = NULL;
    root = search(root, 10);
    root = search(root, 5);
    root = search(root, 15);
    root = search(root, 2);
    root = search(root, 7);

    // Search for a key in the tree
    struct node* foundNode = search(root, 5);

    // If the key is found, print its data
    if (foundNode) {
        printf("Data of the found node: %d\n", foundNode->data);
    } else {
        printf("Key not found\n");
    }

    return 0;
}