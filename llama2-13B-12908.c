//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_SIZE 1024
#define BST_ORDER 257

typedef struct node {
    int key;
    struct node *left;
    struct node *right;
} node_t;

node_t *bst_create(int key) {
    node_t *node = malloc(sizeof(node_t));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

int bst_insert(node_t **root, int key) {
    if (!*root) {
        *root = bst_create(key);
        return 0;
    }

    if (key <= (*root)->key) {
        if (!(*root)->left) {
            (*root)->left = bst_create(key);
        } else {
            bst_insert(&(*root)->left, key);
        }
    } else {
        if (!(*root)->right) {
            (*root)->right = bst_create(key);
        } else {
            bst_insert(&(*root)->right, key);
        }
    }

    return 0;
}

int bst_search(node_t *root, int key) {
    if (!root) {
        return -1;
    }

    if (key == root->key) {
        return 0;
    }

    if (key < root->key) {
        return bst_search(root->left, key);
    } else {
        return bst_search(root->right, key);
    }
}

void bst_traverse(node_t *root) {
    if (root) {
        printf("%d ", root->key);
        bst_traverse(root->left);
        bst_traverse(root->right);
    }
}

int main() {
    node_t *root = NULL;

    bst_insert(&root, 5);
    bst_insert(&root, 3);
    bst_insert(&root, 7);
    bst_insert(&root, 2);
    bst_insert(&root, 4);

    printf("Binary Search Tree:\n");
    bst_traverse(root);

    return 0;
}