//Code Llama-13B DATASET v1.0 Category: Searching algorithm ; Style: future-proof
// Future-proof C Searching Algorithm Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for the search tree
typedef struct node {
    char *key;
    void *value;
    struct node *left;
    struct node *right;
} node_t;

// Define a function to create a new node
node_t *new_node(char *key, void *value) {
    node_t *node = malloc(sizeof(node_t));
    node->key = key;
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Define a function to insert a node into the search tree
void insert_node(node_t **root, char *key, void *value) {
    // If the root is NULL, create a new node and set it as the root
    if (*root == NULL) {
        *root = new_node(key, value);
        return;
    }

    // Find the correct location to insert the new node
    node_t *node = *root;
    while (node != NULL) {
        if (strcmp(key, node->key) < 0) {
            if (node->left == NULL) {
                node->left = new_node(key, value);
                return;
            }
            node = node->left;
        } else if (strcmp(key, node->key) > 0) {
            if (node->right == NULL) {
                node->right = new_node(key, value);
                return;
            }
            node = node->right;
        } else {
            // The key already exists, update the value
            node->value = value;
            return;
        }
    }
}

// Define a function to search for a node in the search tree
node_t *search_node(node_t *root, char *key) {
    // If the root is NULL, the key does not exist
    if (root == NULL) {
        return NULL;
    }

    // Find the correct location to insert the new node
    node_t *node = root;
    while (node != NULL) {
        if (strcmp(key, node->key) < 0) {
            node = node->left;
        } else if (strcmp(key, node->key) > 0) {
            node = node->right;
        } else {
            // The key exists, return the node
            return node;
        }
    }

    // The key does not exist
    return NULL;
}

// Define a function to delete a node from the search tree
void delete_node(node_t **root, char *key) {
    // If the root is NULL, the key does not exist
    if (*root == NULL) {
        return;
    }

    // Find the node to delete
    node_t *node = *root;
    while (node != NULL) {
        if (strcmp(key, node->key) < 0) {
            node = node->left;
        } else if (strcmp(key, node->key) > 0) {
            node = node->right;
        } else {
            // The key exists, delete the node
            node_t *temp = node;
            if (node->left == NULL) {
                *root = node->right;
            } else if (node->right == NULL) {
                *root = node->left;
            } else {
                // Find the smallest node in the right subtree
                node_t *smallest = node->right;
                while (smallest->left != NULL) {
                    smallest = smallest->left;
                }
                temp = smallest;
                temp->left = node->left;
                temp->right = node->right;
                *root = temp;
            }
            free(temp);
            return;
        }
    }
}

int main() {
    // Create a new search tree
    node_t *root = NULL;

    // Insert some nodes into the search tree
    insert_node(&root, "apple", 1);
    insert_node(&root, "banana", 2);
    insert_node(&root, "cherry", 3);

    // Search for a node in the search tree
    node_t *node = search_node(root, "banana");
    if (node != NULL) {
        printf("Found %s with value %d\n", node->key, (int)node->value);
    } else {
        printf("Key not found\n");
    }

    // Delete a node from the search tree
    delete_node(&root, "banana");

    // Search for a node in the search tree again
    node = search_node(root, "banana");
    if (node != NULL) {
        printf("Found %s with value %d\n", node->key, (int)node->value);
    } else {
        printf("Key not found\n");
    }

    // Free the search tree
    free_tree(root);

    return 0;
}

void free_tree(node_t *root) {
    // Free the nodes in the search tree
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}