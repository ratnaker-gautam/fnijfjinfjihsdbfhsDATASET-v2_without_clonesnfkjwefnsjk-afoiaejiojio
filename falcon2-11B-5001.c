//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Node structure for binary search tree
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Function to insert a node into the binary search tree
struct Node* insert_node(struct Node* root, int value) {
    if (root == NULL) {
        struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->data = value;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (value < root->data) {
        root->left = insert_node(root->left, value);
    } else if (value > root->data) {
        root->right = insert_node(root->right, value);
    }

    return root;
}

// Function to search for a node in the binary search tree
struct Node* search_node(struct Node* root, int value) {
    if (root == NULL) {
        return NULL;
    }

    if (value < root->data) {
        return search_node(root->left, value);
    } else if (value > root->data) {
        return search_node(root->right, value);
    }

    return root;
}

// Main function to test the binary search tree
int main() {
    struct Node* root = NULL;

    root = insert_node(root, 50);
    root = insert_node(root, 30);
    root = insert_node(root, 20);
    root = insert_node(root, 40);
    root = insert_node(root, 70);
    root = insert_node(root, 60);
    root = insert_node(root, 80);

    printf("Binary Search Tree:\n");
    print_tree(root);

    int found = 0;
    struct Node* node = search_node(root, 60);

    if (node!= NULL) {
        printf("Node found: %d\n", node->data);
        found = 1;
    } else {
        printf("Node not found\n");
    }

    return 0;
}

// Function to print the binary search tree in pre-order traversal
void print_tree(struct Node* root) {
    if (root == NULL) {
        return;
    }

    printf("%d ", root->data);
    print_tree(root->left);
    print_tree(root->right);
}