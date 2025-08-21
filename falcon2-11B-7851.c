//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

void insert(struct Node **root, int data) {
    if (*root == NULL) {
        *root = (struct Node *)malloc(sizeof(struct Node));
        (*root)->data = data;
        (*root)->left = NULL;
        (*root)->right = NULL;
    } else {
        if (data < (*root)->data) {
            if ((*root)->left == NULL) {
                (*root)->left = (struct Node *)malloc(sizeof(struct Node));
                (*root)->left->data = data;
                (*root)->left->left = NULL;
                (*root)->left->right = NULL;
            } else {
                insert((*root)->left, data);
            }
        } else {
            if ((*root)->right == NULL) {
                (*root)->right = (struct Node *)malloc(sizeof(struct Node));
                (*root)->right->data = data;
                (*root)->right->left = NULL;
                (*root)->right->right = NULL;
            } else {
                insert((*root)->right, data);
            }
        }
    }
}

void inorder(struct Node *root) {
    if (root!= NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int main() {
    struct Node *root = NULL;

    insert(&root, 50);
    insert(&root, 30);
    insert(&root, 20);
    insert(&root, 40);
    insert(&root, 70);
    insert(&root, 60);
    insert(&root, 80);

    printf("Inorder traversal of the binary search tree is: \n");
    inorder(root);

    return 0;
}