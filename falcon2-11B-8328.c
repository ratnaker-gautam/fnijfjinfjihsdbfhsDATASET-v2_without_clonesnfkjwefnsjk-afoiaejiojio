//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

struct node {
    int key;
    struct node *left, *right;
};

struct node *createNode(int key) {
    struct node *newNode = (struct node *)malloc(sizeof(struct node));
    newNode->key = key;
    newNode->left = newNode->right = NULL;
    return newNode;
}

void insert(struct node *root, int key) {
    if (root == NULL) {
        root = createNode(key);
    } else if (key < root->key) {
        insert(root->left, key);
    } else {
        insert(root->right, key);
    }
}

int main() {
    struct node *root = NULL;

    insert(root, 20);
    insert(root, 8);
    insert(root, 22);
    insert(root, 4);
    insert(root, 12);
    insert(root, 14);
    insert(root, 16);
    insert(root, 18);
    insert(root, 24);
    insert(root, 26);
    insert(root, 30);

    printf("BST: ");
    inorder(root);
    printf("\n");

    return 0;
}

void inorder(struct node *node) {
    if (node == NULL) {
        return;
    }

    inorder(node->left);
    printf("%d ", node->key);
    inorder(node->right);
}