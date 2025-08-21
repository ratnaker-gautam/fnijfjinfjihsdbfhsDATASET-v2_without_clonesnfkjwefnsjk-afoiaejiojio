//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A node in the B-tree
typedef struct node {
    int num_keys;
    int keys[10];
    struct node *children[11];
} node;

// A B-tree
typedef struct btree {
    node *root;
} btree;

// Create a new B-tree
btree *new_btree() {
    btree *tree = malloc(sizeof(btree));
    tree->root = NULL;
    return tree;
}

// Insert a key into a B-tree
void insert(btree *tree, int key) {
    // If the B-tree is empty, create a new root node
    if (tree->root == NULL) {
        tree->root = malloc(sizeof(node));
        tree->root->num_keys = 1;
        tree->root->keys[0] = key;
        tree->root->children[0] = NULL;
        tree->root->children[1] = NULL;
        return;
    }

    // Find the leaf node where the key should be inserted
    node *current = tree->root;
    while (current->children[0] != NULL) {
        int i = 0;
        while (i < current->num_keys && key > current->keys[i]) {
            i++;
        }
        current = current->children[i];
    }

    // If the leaf node is full, split it
    if (current->num_keys == 10) {
        node *new_node = malloc(sizeof(node));
        new_node->num_keys = 5;
        for (int i = 5; i < 10; i++) {
            new_node->keys[i - 5] = current->keys[i];
            new_node->children[i - 5] = current->children[i];
        }
        new_node->children[5] = current->children[10];
        current->num_keys = 5;
        for (int i = 0; i < 5; i++) {
            current->children[i + 1] = new_node->children[i];
        }

        // Insert the new key into the current node
        int i = 0;
        while (i < current->num_keys && key > current->keys[i]) {
            i++;
        }
        for (int j = current->num_keys; j > i; j--) {
            current->keys[j] = current->keys[j - 1];
            current->children[j + 1] = current->children[j];
        }
        current->keys[i] = key;
        current->children[i + 1] = new_node;
        current->num_keys++;
    } else {
        // Insert the new key into the leaf node
        int i = 0;
        while (i < current->num_keys && key > current->keys[i]) {
            i++;
        }
        for (int j = current->num_keys; j > i; j--) {
            current->keys[j] = current->keys[j - 1];
            current->children[j + 1] = current->children[j];
        }
        current->keys[i] = key;
        current->children[i + 1] = NULL;
        current->num_keys++;
    }
}

// Print the B-tree
void print_btree(btree *tree) {
    // Print the root node
    print_node(tree->root, 0);
}

// Print a node in the B-tree
void print_node(node *node, int depth) {
    // Print the node's keys and children
    printf("Node at depth %d: ", depth);
    for (int i = 0; i < node->num_keys; i++) {
        printf("%d ", node->keys[i]);
    }
    printf("\n");
    for (int i = 0; i <= node->num_keys; i++) {
        if (node->children[i] != NULL) {
            print_node(node->children[i], depth + 1);
        }
    }
}

// Main function
int main() {
    // Create a new B-tree
    btree *tree = new_btree();

    // Insert some keys into the B-tree
    insert(tree, 10);
    insert(tree, 20);
    insert(tree, 30);
    insert(tree, 40);
    insert(tree, 50);
    insert(tree, 60);
    insert(tree, 70);
    insert(tree, 80);
    insert(tree, 90);
    insert(tree, 100);

    // Print the B-tree
    print_btree(tree);

    return 0;
}