//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_KEY_LEN 20

// Node structure to represent a binary search tree
struct node {
    int key;
    struct node *left, *right;
};

// Function to create a new node
struct node* new_node(int key) {
    struct node* node = (struct node*) malloc(sizeof(struct node));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a key into the binary search tree
void insert(struct node** root, int key) {
    struct node* current = *root;

    while (current != NULL) {
        if (key < current->key) {
            if (current->left == NULL) {
                current->left = new_node(key);
                break;
            } else {
                insert( &current->left, key );
            }
        } else if (key > current->key) {
            if (current->right == NULL) {
                current->right = new_node(key);
                break;
            } else {
                insert( &current->right, key );
            }
        }
        current = current->key == key ? current : NULL;
    }
}

// Function to search for a key in the binary search tree
struct node* search(struct node* root, int key) {
    struct node* current = root;

    while (current != NULL) {
        if (key < current->key) {
            current = current->left;
        } else if (key > current->key) {
            current = current->right;
        } else {
            return current;
        }
    }

    return NULL;
}

// Function to print the binary search tree
void print(struct node* root) {
    if (root == NULL) {
        return;
    }

    print(root->left);
    printf("%d ", root->key);
    print(root->right);
}

int main() {
    struct node* root = NULL;

    // Insert some keys into the binary search tree
    insert(&root, 5);
    insert(&root, 20);
    insert(&root, 10);
    insert(&root, 30);
    insert(&root, 40);
    insert(&root, 60);

    // Search for a key in the binary search tree
    struct node* node = search(root, 30);

    // Print the binary search tree
    print(root);

    return 0;
}