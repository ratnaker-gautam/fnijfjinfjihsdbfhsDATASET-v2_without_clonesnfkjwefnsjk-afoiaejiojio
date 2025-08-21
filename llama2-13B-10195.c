//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: scientific
// BinarySearchTree.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node struct for binary search tree
struct Node {
    int key;
    struct Node* left;
    struct Node* right;
};

// Function to create a new node with a given key
struct Node* newNode(int key) {
    struct Node* node = (struct Node*) malloc(sizeof(struct Node));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a key into the binary search tree
void insert(struct Node** root, int key) {
    struct Node* current = *root;

    if (current == NULL) {
        // If the tree is empty, create a new node with the given key
        *root = newNode(key);
        return;
    }

    // Compare the given key with the current node's key
    if (key < current->key) {
        // If the given key is less than the current node's key,
        // insert the key to the left subtree
        if (current->left == NULL) {
            current->left = newNode(key);
        } else {
            insert( &current->left, key );
        }
    } else {
        // If the given key is greater than the current node's key,
        // insert the key to the right subtree
        if (current->right == NULL) {
            current->right = newNode(key);
        } else {
            insert( &current->right, key );
        }
    }
}

// Function to search for a key in the binary search tree
struct Node* search(struct Node* root, int key) {
    struct Node* current = root;

    while (current != NULL) {
        // Compare the given key with the current node's key
        if (key < current->key) {
            // If the given key is less than the current node's key,
            // search the left subtree
            current = current->left;
        } else if (key > current->key) {
            // If the given key is greater than the current node's key,
            // search the right subtree
            current = current->right;
        } else {
            // If the given key matches the current node's key,
            // return the current node
            return current;
        }
    }

    // If the search key is not found in the tree, return NULL
    return NULL;
}

int main() {
    struct Node* root = NULL;

    // Insert some keys into the binary search tree
    insert(&root, 20);
    insert(&root, 10);
    insert(&root, 30);
    insert(&root, 40);
    insert(&root, 50);

    // Search for a key in the binary search tree
    struct Node* node = search(root, 35);

    // Print the found node, or print "Not found" if the key is not found
    if (node != NULL) {
        printf("Found node with key %d\n", node->key);
    } else {
        printf("Not found\n");
    }

    return 0;
}