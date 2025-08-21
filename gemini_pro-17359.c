//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char data;
    struct node *left;
    struct node *right;
} node;

node *create_node(char data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

void insert_node(node **root, char data) {
    if (*root == NULL) {
        *root = create_node(data);
    } else if (data < (*root)->data) {
        insert_node(&(*root)->left, data);
    } else {
        insert_node(&(*root)->right, data);
    }
}

void inorder_traversal(node *root) {
    if (root != NULL) {
        inorder_traversal(root->left);
        printf("%c ", root->data);
        inorder_traversal(root->right);
    }
}

void preorder_traversal(node *root) {
    if (root != NULL) {
        printf("%c ", root->data);
        preorder_traversal(root->left);
        preorder_traversal(root->right);
    }
}

void postorder_traversal(node *root) {
    if (root != NULL) {
        postorder_traversal(root->left);
        postorder_traversal(root->right);
        printf("%c ", root->data);
    }
}

int main() {
    node *root = NULL;
    char data[] = "ABCDEFGHIJ";
    for (int i = 0; i < strlen(data); i++) {
        insert_node(&root, data[i]);
    }
    printf("Inorder traversal: ");
    inorder_traversal(root);
    printf("\n");
    printf("Preorder traversal: ");
    preorder_traversal(root);
    printf("\n");
    printf("Postorder traversal: ");
    postorder_traversal(root);
    printf("\n");
    return 0;
}