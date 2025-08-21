//GEMINI-pro DATASET v1.0 Category: Educational ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a custom data structure to represent a node in a binary tree
typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} node_t;

// Function to create a new node with the given data
node_t *create_node(int data) {
    node_t *new_node = malloc(sizeof(node_t));
    if (new_node == NULL) {
        printf("Error allocating memory for new node");
        exit(1);
    }
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Function to insert a new node into the binary tree with the given root
node_t *insert_node(node_t *root, int data) {
    if (root == NULL) {
        // If the tree is empty, create a new node and make it the root
        return create_node(data);
    } else {
        // If the tree is not empty, insert the new node into the appropriate subtree
        if (data <= root->data) {
            // If the data is less than or equal to the data in the root, insert it into the left subtree
            root->left = insert_node(root->left, data);
        } else {
            // If the data is greater than the data in the root, insert it into the right subtree
            root->right = insert_node(root->right, data);
        }
        return root;
    }
}

// Function to search for a node with the given data in the binary tree with the given root
node_t *search_node(node_t *root, int data) {
    if (root == NULL) {
        // If the tree is empty, the node does not exist
        return NULL;
    } else {
        // If the tree is not empty, search for the node in the appropriate subtree
        if (data == root->data) {
            // If the data is equal to the data in the root, the node has been found
            return root;
        } else if (data < root->data) {
            // If the data is less than the data in the root, search for the node in the left subtree
            return search_node(root->left, data);
        } else {
            // If the data is greater than the data in the root, search for the node in the right subtree
            return search_node(root->right, data);
        }
    }
}

// Function to print the binary tree in preorder traversal
void preorder_traversal(node_t *root) {
    if (root != NULL) {
        // Print the data in the root node
        printf("%d ", root->data);
        // Recursively print the left subtree
        preorder_traversal(root->left);
        // Recursively print the right subtree
        preorder_traversal(root->right);
    }
}

// Function to print the binary tree in inorder traversal
void inorder_traversal(node_t *root) {
    if (root != NULL) {
        // Recursively print the left subtree
        inorder_traversal(root->left);
        // Print the data in the root node
        printf("%d ", root->data);
        // Recursively print the right subtree
        inorder_traversal(root->right);
    }
}

// Function to print the binary tree in postorder traversal
void postorder_traversal(node_t *root) {
    if (root != NULL) {
        // Recursively print the left subtree
        postorder_traversal(root->left);
        // Recursively print the right subtree
        postorder_traversal(root->right);
        // Print the data in the root node
        printf("%d ", root->data);
    }
}

// Function to free the memory allocated for the binary tree
void free_tree(node_t *root) {
    if (root != NULL) {
        // Recursively free the left subtree
        free_tree(root->left);
        // Recursively free the right subtree
        free_tree(root->right);
        // Free the memory allocated for the root node
        free(root);
    }
}

int main() {
    // Create a binary tree
    node_t *root = NULL;
    root = insert_node(root, 10);
    root = insert_node(root, 5);
    root = insert_node(root, 15);
    root = insert_node(root, 2);
    root = insert_node(root, 7);
    root = insert_node(root, 12);
    root = insert_node(root, 20);

    // Print the binary tree in preorder traversal
    printf("Preorder traversal: ");
    preorder_traversal(root);
    printf("\n");

    // Print the binary tree in inorder traversal
    printf("Inorder traversal: ");
    inorder_traversal(root);
    printf("\n");

    // Print the binary tree in postorder traversal
    printf("Postorder traversal: ");
    postorder_traversal(root);
    printf("\n");

    // Search for a node with the data 12 in the binary tree
    node_t *found_node = search_node(root, 12);
    if (found_node != NULL) {
        printf("Node with data 12 found!\n");
    } else {
        printf("Node with data 12 not found.\n");
    }

    // Search for a node with the data 25 in the binary tree
    found_node = search_node(root, 25);
    if (found_node != NULL) {
        printf("Node with data 25 found!\n");
    } else {
        printf("Node with data 25 not found.\n");
    }

    // Free the memory allocated for the binary tree
    free_tree(root);

    return 0;
}