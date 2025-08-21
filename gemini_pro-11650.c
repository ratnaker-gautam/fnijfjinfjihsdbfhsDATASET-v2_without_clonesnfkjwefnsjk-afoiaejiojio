//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEPTH 10

typedef struct node {
    char *data;
    struct node *left;
    struct node *right;
} node;

// Create a new node.
node *create_node(char *data) {
    node *new_node = malloc(sizeof(node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->data = strdup(data);
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Insert a node into a binary tree.
void insert_node(node **root, char *data) {
    if (*root == NULL) {
        *root = create_node(data);
        return;
    }
    if (strcmp(data, (*root)->data) < 0) {
        insert_node(&(*root)->left, data);
    } else {
        insert_node(&(*root)->right, data);
    }
}

// Print a binary tree in preorder.
void preorder(node *root) {
    if (root == NULL) {
        return;
    }
    printf("%s\n", root->data);
    preorder(root->left);
    preorder(root->right);
}

// Print a binary tree in inorder.
void inorder(node *root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%s\n", root->data);
    inorder(root->right);
}

// Print a binary tree in postorder.
void postorder(node *root) {
    if (root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%s\n", root->data);
}

// Free a binary tree.
void free_tree(node *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root->data);
    free(root);
}

// Driver program.
int main() {
    node *root = NULL;
    insert_node(&root, "5");
    insert_node(&root, "3");
    insert_node(&root, "7");
    insert_node(&root, "2");
    insert_node(&root, "4");
    insert_node(&root, "6");
    insert_node(&root, "8");
    printf("Preorder: ");
    preorder(root);
    printf("\n");
    printf("Inorder: ");
    inorder(root);
    printf("\n");
    printf("Postorder: ");
    postorder(root);
    printf("\n");
    free_tree(root);
    return 0;
}