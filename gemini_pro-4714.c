//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// A binary tree node
struct node {
    int data;
    struct node *left;
    struct node *right;
};

// Create a new binary tree node
struct node *create_node(int data) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    if (new_node == NULL) {
        printf("Error: Failed to allocate memory for new node.\n");
        return NULL;
    }
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Insert a new node into a binary search tree
struct node *insert_node(struct node *root, int data) {
    if (root == NULL) {
        // If the tree is empty, create a new node and make it the root
        return create_node(data);
    } else if (data < root->data) {
        // If the data is less than the root's data, insert it into the left subtree
        root->left = insert_node(root->left, data);
    } else if (data > root->data) {
        // If the data is greater than the root's data, insert it into the right subtree
        root->right = insert_node(root->right, data);
    } else {
        // If the data is equal to the root's data, do nothing (duplicates are not allowed)
    }
    return root;
}

// Search for a node in a binary search tree
struct node *search_node(struct node *root, int data) {
    if (root == NULL) {
        // If the tree is empty, the node is not found
        return NULL;
    } else if (data < root->data) {
        // If the data is less than the root's data, search for it in the left subtree
        return search_node(root->left, data);
    } else if (data > root->data) {
        // If the data is greater than the root's data, search for it in the right subtree
        return search_node(root->right, data);
    } else {
        // If the data is equal to the root's data, the node is found
        return root;
    }
}

// Print the nodes of a binary search tree in order
void print_tree(struct node *root) {
    if (root == NULL) {
        return;
    }
    print_tree(root->left);
    printf("%d ", root->data);
    print_tree(root->right);
}

// Delete a node from a binary search tree
struct node *delete_node(struct node *root, int data) {
    if (root == NULL) {
        // If the tree is empty, the node is not found
        return NULL;
    } else if (data < root->data) {
        // If the data is less than the root's data, delete it from the left subtree
        root->left = delete_node(root->left, data);
    } else if (data > root->data) {
        // If the data is greater than the root's data, delete it from the right subtree
        root->right = delete_node(root->right, data);
    } else {
        // If the data is equal to the root's data, delete the node
        if (root->left == NULL) {
            // If the node has no left child, replace it with its right child
            struct node *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            // If the node has no right child, replace it with its left child
            struct node *temp = root->left;
            free(root);
            return temp;
        } else {
            // If the node has both left and right children, find its successor
            struct node *successor = root->right;
            while (successor->left != NULL) {
                successor = successor->left;
            }
            // Copy the successor's data into the root node
            root->data = successor->data;
            // Delete the successor node
            root->right = delete_node(root->right, successor->data);
        }
    }
    return root;
}

// Destroy a binary search tree
void destroy_tree(struct node *root) {
    if (root == NULL) {
        return;
    }
    destroy_tree(root->left);
    destroy_tree(root->right);
    free(root);
}

// Main function
int main() {
    // Create a binary search tree
    struct node *root = NULL;
    root = insert_node(root, 10);
    root = insert_node(root, 5);
    root = insert_node(root, 15);
    root = insert_node(root, 2);
    root = insert_node(root, 7);
    root = insert_node(root, 12);
    root = insert_node(root, 20);

    // Print the nodes of the binary search tree in order
    printf("Nodes in the binary search tree in order: ");
    print_tree(root);
    printf("\n");

    // Search for a node in the binary search tree
    struct node *found_node = search_node(root, 7);
    if (found_node != NULL) {
        printf("Node with data %d found in the binary search tree.\n", found_node->data);
    } else {
        printf("Node with data 7 not found in the binary search tree.\n");
    }

    // Delete a node from the binary search tree
    root = delete_node(root, 7);

    // Print the nodes of the binary search tree in order
    printf("Nodes in the binary search tree in order after deleting node with data 7: ");
    print_tree(root);
    printf("\n");

    // Destroy the binary search tree
    destroy_tree(root);

    return 0;
}