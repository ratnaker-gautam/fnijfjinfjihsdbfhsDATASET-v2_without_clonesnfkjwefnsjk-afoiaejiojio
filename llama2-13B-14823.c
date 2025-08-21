//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a binary search tree node
struct BSTNode {
    int data;
    struct BSTNode *left, *right;
};

// Function to create a new binary search tree node
struct BSTNode *newNode(int data) {
    struct BSTNode *node = malloc(sizeof(struct BSTNode));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// Function to insert an element into the binary search tree
void insert(struct BSTNode **root, int data) {
    if (!*root) {
        *root = newNode(data);
        return;
    }

    if (data < (*root)->data) {
        insert(&(*root)->left, data);
    } else {
        insert(&(*root)->right, data);
    }
}

// Function to delete an element from the binary search tree
void delete(struct BSTNode **root, int data) {
    if (!*root) {
        return;
    }

    if (data < (*root)->data) {
        delete(&(*root)->left, data);
    } else {
        delete(&(*root)->right, data);
    }

    if ((*root)->left == NULL && (*root)->right == NULL) {
        free(*root);
        *root = NULL;
    }
}

// Function to search for an element in the binary search tree
int search(struct BSTNode *root, int data) {
    if (!root) {
        return -1;
    }

    if (data < root->data) {
        return search(root->left, data);
    } else if (data > root->data) {
        return search(root->right, data);
    } else {
        return 0;
    }
}

int main() {
    struct BSTNode *root = NULL;

    insert(&root, 5);
    insert(&root, 3);
    insert(&root, 7);
    insert(&root, 2);
    insert(&root, 4);

    printf("Before deletion: ");
    printBST(root);

    delete(&root, 5);

    printf("After deletion: ");
    printBST(root);

    return 0;
}

// Function to print the binary search tree
void printBST(struct BSTNode *root) {
    if (!root) {
        return;
    }

    printf("%d ", root->data);

    printBST(root->left);
    printBST(root->right);
}