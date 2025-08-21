//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: mathematical
#include <stdio.h>

struct node {
    int key;
    struct node *left, *right;
};

struct node* newNode(int key) {
    struct node* node = (struct node*) malloc(sizeof(struct node));
    node->key = key;
    node->left = node->right = NULL;
    return node;
}

struct node* insert(struct node* node, int key) {
    if (node == NULL) {
        return newNode(key);
    }
    if (key < node->key) {
        node->left = insert(node->left, key);
    } else if (key > node->key) {
        node->right = insert(node->right, key);
    }
    return node;
}

int main() {
    struct node* root = NULL;
    insert(root, 10);
    insert(root, 20);
    insert(root, 30);
    insert(root, 5);
    insert(root, 15);
    insert(root, 25);
    insert(root, 35);
    insert(root, 40);
    insert(root, 50);
    insert(root, 60);
    insert(root, 70);
    insert(root, 80);
    insert(root, 90);
    insert(root, 100);

    printf("Preorder traversal of the binary search tree is:\n");
    preorderTraversal(root);
    printf("\n");

    printf("Inorder traversal of the binary search tree is:\n");
    inorderTraversal(root);
    printf("\n");

    printf("Postorder traversal of the binary search tree is:\n");
    postorderTraversal(root);
    printf("\n");

    return 0;
}

void preorderTraversal(struct node* node) {
    if (node!= NULL) {
        printf("%d ", node->key);
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }
}

void inorderTraversal(struct node* node) {
    if (node!= NULL) {
        inorderTraversal(node->left);
        printf("%d ", node->key);
        inorderTraversal(node->right);
    }
}

void postorderTraversal(struct node* node) {
    if (node!= NULL) {
        postorderTraversal(node->left);
        postorderTraversal(node->right);
        printf("%d ", node->key);
    }
}