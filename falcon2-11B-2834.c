//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    int key;
    struct node* left;
    struct node* right;
};

struct node* insert(struct node* root, int key) {
    if (root == NULL) {
        root = (struct node*)malloc(sizeof(struct node));
        root->key = key;
        root->left = NULL;
        root->right = NULL;
        return root;
    }
    else if (root->key < key) {
        root->right = insert(root->right, key);
    }
    else {
        root->left = insert(root->left, key);
    }
    return root;
}

int main() {
    struct node* root = NULL;

    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);
    root = insert(root, 40);
    root = insert(root, 50);
    root = insert(root, 60);
    root = insert(root, 70);
    root = insert(root, 80);
    root = insert(root, 90);
    root = insert(root, 100);

    printf("Inorder traversal of the tree is: ");
    inorder(root);

    return 0;
}

void inorder(struct node* root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}