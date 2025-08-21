//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

struct node {
    int key;
    struct node *left, *right;
};

void insert(struct node **root, int key) {
    if (!*root) {
        *root = (struct node *)malloc(sizeof(struct node));
        (*root)->key = key;
        (*root)->left = (*root)->right = NULL;
    } else {
        if (key < (*root)->key) {
            if (!(*root)->left) {
                *root = (struct node *)malloc(sizeof(struct node));
                (*root)->key = key;
                (*root)->left = (*root)->right = NULL;
                (*root)->left = *root;
            } else {
                insert(&(*root)->left, key);
            }
        } else if (key > (*root)->key) {
            if (!(*root)->right) {
                *root = (struct node *)malloc(sizeof(struct node));
                (*root)->key = key;
                (*root)->left = (*root)->right = NULL;
                (*root)->right = *root;
            } else {
                insert(&(*root)->right, key);
            }
        } else {
            // If the key is already in the tree, do nothing
        }
    }
}

int main() {
    struct node *root = NULL;
    insert(&root, 1);
    insert(&root, 2);
    insert(&root, 3);
    insert(&root, 4);
    insert(&root, 5);
    printf("Inorder traversal: ");
    inorder(&root);
    return 0;
}

void inorder(struct node *node) {
    if (node) {
        inorder(node->left);
        printf("%d ", node->key);
        inorder(node->right);
    }
}