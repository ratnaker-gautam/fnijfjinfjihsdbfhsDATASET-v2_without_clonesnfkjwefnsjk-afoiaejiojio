//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// A binary tree node
struct node {
    int key;
    struct node *left;
    struct node *right;
};

// Insert a new key into the BST
struct node *insert(struct node *root, int key) {
    if (root == NULL)
        return (struct node *)malloc(sizeof(struct node));

    if (key < root->key)
        root->left = insert(root->left, key);
    else
        root->right = insert(root->right, key);

    return root;
}

// Delete a key from the BST
struct node *delete_key(struct node *root, int key) {
    if (root == NULL)
        return root;

    if (key < root->key)
        root->left = delete_key(root->left, key);
    else if (key > root->key)
        root->right = delete_key(root->right, key);
    else {
        if (root->left == NULL)
            return root->right;
        else if (root->right == NULL)
            return root->left;

        root->key = minValue(root->right);
        root->right = delete_key(root->right, root->key);
    }

    return root;
}

// Find the minimum value in a binary tree
int minValue(struct node *node) {
    struct node *curr = node;

    while (curr->left!= NULL)
        curr = curr->left;

    return curr->key;
}

// Print all the values in the BST in inorder traversal
void inorder_traversal(struct node *node) {
    if (node!= NULL) {
        inorder_traversal(node->left);
        printf("%d ", node->key);
        inorder_traversal(node->right);
    }
}

int main() {
    struct node *root = NULL;

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 70);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Inorder traversal of BST: ");
    inorder_traversal(root);

    printf("\n");

    delete_key(root, 50);
    delete_key(root, 60);

    printf("Inorder traversal of BST after deleting nodes with key 50 and 60: ");
    inorder_traversal(root);

    return 0;
}