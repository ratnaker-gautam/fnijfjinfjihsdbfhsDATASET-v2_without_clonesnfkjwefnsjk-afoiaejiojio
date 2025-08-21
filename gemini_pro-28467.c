//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Define the structure of a node in the binary tree
typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} node_t;

// Create a new node with the given data
node_t *create_node(int data) {
    node_t *new_node = malloc(sizeof(node_t));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Insert a new node into the binary tree
void insert_node(node_t **root, int data) {
    if (*root == NULL) {
        *root = create_node(data);
        return;
    }
    if (data < (*root)->data) {
        insert_node(&(*root)->left, data);
    } else {
        insert_node(&(*root)->right, data);
    }
}

// Search for a node in the binary tree
node_t *search_node(node_t *root, int data) {
    if (root == NULL) {
        return NULL;
    }
    if (root->data == data) {
        return root;
    }
    if (data < root->data) {
        return search_node(root->left, data);
    } else {
        return search_node(root->right, data);
    }
}

// Delete a node from the binary tree
void delete_node(node_t **root, int data) {
    if (*root == NULL) {
        return;
    }
    if (data < (*root)->data) {
        delete_node(&(*root)->left, data);
    } else if (data > (*root)->data) {
        delete_node(&(*root)->right, data);
    } else {
        // We found the node to delete
        if ((*root)->left == NULL) {
            // The node has no left child
            node_t *temp = *root;
            *root = (*root)->right;
            free(temp);
        } else if ((*root)->right == NULL) {
            // The node has no right child
            node_t *temp = *root;
            *root = (*root)->left;
            free(temp);
        } else {
            // The node has two children
            node_t *temp = (*root)->left;
            while (temp->right != NULL) {
                temp = temp->right;
            }
            (*root)->data = temp->data;
            delete_node(&(*root)->left, temp->data);
        }
    }
}

// Print the binary tree in preorder traversal
void preorder_traversal(node_t *root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    preorder_traversal(root->left);
    preorder_traversal(root->right);
}

// Print the binary tree in inorder traversal
void inorder_traversal(node_t *root) {
    if (root == NULL) {
        return;
    }
    inorder_traversal(root->left);
    printf("%d ", root->data);
    inorder_traversal(root->right);
}

// Print the binary tree in postorder traversal
void postorder_traversal(node_t *root) {
    if (root == NULL) {
        return;
    }
    postorder_traversal(root->left);
    postorder_traversal(root->right);
    printf("%d ", root->data);
}

// Free the binary tree
void free_tree(node_t *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main() {
    // Create the root node of the binary tree
    node_t *root = create_node(10);

    // Insert some nodes into the binary tree
    insert_node(&root, 5);
    insert_node(&root, 15);
    insert_node(&root, 2);
    insert_node(&root, 7);
    insert_node(&root, 12);
    insert_node(&root, 20);

    // Search for a node in the binary tree
    node_t *found_node = search_node(root, 15);
    if (found_node != NULL) {
        printf("Found node with data %d\n", found_node->data);
    } else {
        printf("Node not found\n");
    }

    // Delete a node from the binary tree
    delete_node(&root, 15);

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

    // Free the binary tree
    free_tree(root);

    return 0;
}