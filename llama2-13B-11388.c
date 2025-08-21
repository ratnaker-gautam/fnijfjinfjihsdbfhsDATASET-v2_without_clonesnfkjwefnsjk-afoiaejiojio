//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node struct for the binary search tree
struct Node {
    int data;
    struct Node *left, *right;
};

// Function to create a new node with a given value
struct Node* newNode(int data) {
    struct Node* node = malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// Function to insert a value into the binary search tree
void insert(struct Node** root, int data) {
    struct Node* node = *root;
    if (!node) {
        *root = newNode(data);
        return;
    }

    if (data < node->data) {
        if (node->left == NULL) {
            node->left = newNode(data);
        } else {
            insert(node->left, data);
        }
    } else if (data > node->data) {
        if (node->right == NULL) {
            node->right = newNode(data);
        } else {
            insert(node->right, data);
        }
    }
}

// Function to search for a value in the binary search tree
struct Node* search(struct Node* root, int data) {
    if (!root) {
        return NULL;
    }

    if (data < root->data) {
        return search(root->left, data);
    } else if (data > root->data) {
        return search(root->right, data);
    } else {
        return root;
    }
}

// Function to traverse the binary search tree
void traverse(struct Node* root) {
    if (root) {
        traverse(root->left);
        printf("%d ", root->data);
        traverse(root->right);
    }
}

int main() {
    struct Node* root = NULL;

    // Insert some values into the binary search tree
    insert(&root, 10);
    insert(&root, 5);
    insert(&root, 8);
    insert(&root, 2);
    insert(&root, 3);
    insert(&root, 1);
    insert(&root, 6);
    insert(&root, 4);

    // Search for a value in the binary search tree
    struct Node* node = search(root, 5);
    if (node) {
        printf("Value found at %d\n", node->data);
    } else {
        printf("Value not found\n");
    }

    // Traverse the binary search tree
    traverse(root);

    return 0;
}