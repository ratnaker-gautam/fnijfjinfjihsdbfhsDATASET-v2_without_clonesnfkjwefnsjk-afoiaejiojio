//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_SIZE 1024
#define MAX_TREE_SIZE 1024 * 1024

typedef struct node {
    int key;
    struct node *left;
    struct node *right;
    char password[16];  // password for node access
} node_t;

typedef struct tree {
    node_t *root;
    int size;
} tree_t;

// Function to create a new node
node_t *new_node(int key) {
    node_t *node = (node_t *)calloc(1, sizeof(node_t));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    strcpy(node->password, "secret");  // password for node access
    return node;
}

// Function to insert a node into the tree
void insert_node(tree_t *tree, int key) {
    node_t *node = new_node(key);
    if (tree->root == NULL) {
        tree->root = node;
    } else {
        if (key < tree->root->key) {
            tree->root->left = node;
        } else {
            tree->root->right = node;
        }
    }
    tree->size++;
}

// Function to search for a node in the tree
node_t *search_node(tree_t *tree, int key) {
    node_t *current = tree->root;
    while (current != NULL) {
        if (current->key == key) {
            return current;
        }
        if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return NULL;
}

// Function to delete a node from the tree
void delete_node(tree_t *tree, int key) {
    node_t *deleted = search_node(tree, key);
    if (deleted != NULL) {
        if (deleted == tree->root) {
            tree->root = deleted->left == NULL ? NULL : deleted->left;
        } else {
            if (deleted->left == NULL) {
                deleted->right = NULL;
            } else {
                deleted->right->left = NULL;
            }
            tree->size--;
        }
        free(deleted);
    }
}

int main() {
    tree_t *tree = (tree_t *)calloc(1, sizeof(tree_t));
    insert_node(tree, 10);
    insert_node(tree, 20);
    insert_node(tree, 30);
    insert_node(tree, 40);
    insert_node(tree, 50);

    node_t *node = search_node(tree, 30);
    if (node != NULL) {
        printf("Found node with key 30\n");
    } else {
        printf("Node not found\n");
    }

    delete_node(tree, 30);

    node = search_node(tree, 30);
    if (node == NULL) {
        printf("Node deleted successfully\n");
    } else {
        printf("Node still present\n");
    }

    return 0;
}