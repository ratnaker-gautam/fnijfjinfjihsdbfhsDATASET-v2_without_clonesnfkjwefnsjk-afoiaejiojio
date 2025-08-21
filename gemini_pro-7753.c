//GEMINI-pro DATASET v1.0 Category: Educational ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom data structure to represent a node in a binary tree
typedef struct node {
    char data;
    struct node *left;
    struct node *right;
} node_t;

// Helper function to create a new node
node_t *create_node(char data) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    if (new_node == NULL) {
        printf("Error allocating memory for new node\n");
        exit(1);
    }
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Function to insert a new node into a binary tree
node_t *insert_node(node_t *root, char data) {
    if (root == NULL) {
        return create_node(data);
    } else if (data < root->data) {
        root->left = insert_node(root->left, data);
    } else {
        root->right = insert_node(root->right, data);
    }
    return root;
}

// Helper function to find the minimum value in a binary tree
node_t *find_min(node_t *root) {
    if (root == NULL) {
        return NULL;
    } else if (root->left == NULL) {
        return root;
    } else {
        return find_min(root->left);
    }
}

// Function to delete a node from a binary tree
node_t *delete_node(node_t *root, char data) {
    if (root == NULL) {
        return NULL;
    } else if (data < root->data) {
        root->left = delete_node(root->left, data);
    } else if (data > root->data) {
        root->right = delete_node(root->right, data);
    } else {
        if (root->left == NULL) {
            node_t *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            node_t *temp = root->left;
            free(root);
            return temp;
        } else {
            node_t *temp = find_min(root->right);
            root->data = temp->data;
            root->right = delete_node(root->right, temp->data);
        }
    }
    return root;
}

// Function to search for a value in a binary tree
node_t *search_node(node_t *root, char data) {
    if (root == NULL) {
        return NULL;
    } else if (data < root->data) {
        return search_node(root->left, data);
    } else if (data > root->data) {
        return search_node(root->right, data);
    } else {
        return root;
    }
}

// Function to print the pre-order traversal of a binary tree
void preorder_traversal(node_t *root) {
    if (root == NULL) {
        return;
    }
    printf("%c ", root->data);
    preorder_traversal(root->left);
    preorder_traversal(root->right);
}

// Function to print the in-order traversal of a binary tree
void inorder_traversal(node_t *root) {
    if (root == NULL) {
        return;
    }
    inorder_traversal(root->left);
    printf("%c ", root->data);
    inorder_traversal(root->right);
}

// Function to print the post-order traversal of a binary tree
void postorder_traversal(node_t *root) {
    if (root == NULL) {
        return;
    }
    postorder_traversal(root->left);
    postorder_traversal(root->right);
    printf("%c ", root->data);
}

// Driver code
int main() {
    // Create a binary tree
    node_t *root = NULL;
    root = insert_node(root, 'F');
    root = insert_node(root, 'B');
    root = insert_node(root, 'G');
    root = insert_node(root, 'A');
    root = insert_node(root, 'D');
    root = insert_node(root, 'C');
    root = insert_node(root, 'E');

    // Print the binary tree
    printf("Pre-order traversal:\n");
    preorder_traversal(root);
    printf("\n");
    printf("In-order traversal:\n");
    inorder_traversal(root);
    printf("\n");
    printf("Post-order traversal:\n");
    postorder_traversal(root);
    printf("\n");

    // Search for a value in the binary tree
    node_t *found_node = search_node(root, 'C');
    if (found_node != NULL) {
        printf("Found node with data %c\n", found_node->data);
    } else {
        printf("Node not found\n");
    }

    // Delete a node from the binary tree
    root = delete_node(root, 'D');
    printf("Binary tree after deleting node with data D:\n");
    inorder_traversal(root);
    printf("\n");

    // Free the memory allocated for the binary tree
    free(root);
    return 0;
}