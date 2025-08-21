//Code Llama-13B DATASET v1.0 Category: Searching algorithm ; Style: protected
#include <stdio.h>
    #include <stdlib.h>

    typedef struct node {
        int key;
        struct node *left;
        struct node *right;
    } node;

    int compare(node *a, node *b) {
        if (a->key < b->key) {
            return -1;
        } else if (a->key > b->key) {
            return 1;
        } else {
            return 0;
        }
    }

    node* search(node *root, int key) {
        if (root == NULL) {
            return NULL;
        }

        if (root->key == key) {
            return root;
        }

        if (compare(root, key) < 0) {
            return search(root->left, key);
        } else {
            return search(root->right, key);
        }
    }

    int main() {
        node *root = NULL;
        int key = 10;

        // Search for the key
        node *result = search(root, key);

        // Print the result
        if (result == NULL) {
            printf("Key not found\n");
        } else {
            printf("Key found at %p\n", result);
        }

        return 0;
    }