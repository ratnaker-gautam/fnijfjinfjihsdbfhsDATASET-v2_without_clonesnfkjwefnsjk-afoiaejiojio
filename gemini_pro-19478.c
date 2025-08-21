//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define a custom data structure to represent a node in a binary tree
typedef struct node {
    int value;
    struct node *left;
    struct node *right;
} node_t;

// Create a new node with the given value
node_t *create_node(int value) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->value = value;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Insert a new node into a binary tree
void insert_node(node_t **root, int value) {
    if (*root == NULL) {
        *root = create_node(value);
    } else if (value < (*root)->value) {
        insert_node(&(*root)->left, value);
    } else {
        insert_node(&(*root)->right, value);
    }
}

// Print a binary tree in a visual format
void print_tree(node_t *root) {
    if (root == NULL) {
        return;
    }

    // Get the height of the tree
    int height = get_height(root);

    // Create an array of strings to store the tree
    char **tree = malloc(sizeof(char *) * height);
    for (int i = 0; i < height; i++) {
        tree[i] = malloc(sizeof(char) * (1 << (height - i)));
    }

    // Fill the array with spaces
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < (1 << (height - i)); j++) {
            tree[i][j] = ' ';
        }
    }

    // Insert the nodes into the array
    insert_nodes(root, tree, 0, 0, (1 << (height - 1)) - 1);

    // Print the array
    for (int i = 0; i < height; i++) {
        printf("%s\n", tree[i]);
    }

    // Free the memory allocated for the array
    for (int i = 0; i < height; i++) {
        free(tree[i]);
    }
    free(tree);
}

// Get the height of a binary tree
int get_height(node_t *root) {
    if (root == NULL) {
        return 0;
    } else {
        int left_height = get_height(root->left);
        int right_height = get_height(root->right);
        return 1 + (left_height > right_height ? left_height : right_height);
    }
}

// Insert the nodes into the array
void insert_nodes(node_t *root, char **tree, int level, int start, int end) {
    if (root == NULL) {
        return;
    }

    int mid = (start + end) / 2;
    tree[level][mid] = root->value;
    insert_nodes(root->left, tree, level + 1, start, mid - 1);
    insert_nodes(root->right, tree, level + 1, mid + 1, end);
}

// Main function
int main() {
    // Create a binary tree
    node_t *root = NULL;
    insert_node(&root, 10);
    insert_node(&root, 5);
    insert_node(&root, 15);
    insert_node(&root, 2);
    insert_node(&root, 7);
    insert_node(&root, 12);
    insert_node(&root, 20);

    // Print the binary tree in a visual format
    print_tree(root);

    return 0;
}