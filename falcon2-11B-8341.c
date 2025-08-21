//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: beginner-friendly
#include <stdio.h>

#define MAX_SIZE 20

typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} node;

node *createNode(int data) {
    node *newNode = (node *)malloc(sizeof(node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

int main() {
    node *root = NULL;

    root = createNode(50);
    root->left = createNode(30);
    root->right = createNode(70);
    root->left->left = createNode(20);
    root->left->right = createNode(40);
    root->right->left = createNode(60);
    root->right->right = createNode(80);

    printf("Inorder traversal of the tree is: ");
    inorder(root);
    printf("\n");

    printf("Preorder traversal of the tree is: ");
    preorder(root);
    printf("\n");

    printf("Postorder traversal of the tree is: ");
    postorder(root);
    printf("\n");

    return 0;
}

void inorder(node *root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(node *root) {
    if (root == NULL)
        return;

    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(node *root) {
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}