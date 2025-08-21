//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

typedef struct bst_node {
    int data;
    struct bst_node *left;
    struct bst_node *right;
} bst_node_t;

bst_node_t *bst_create_node(int data) {
    bst_node_t *node = (bst_node_t *)malloc(sizeof(bst_node_t));
    if (node == NULL) {
        return NULL;
    }
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void bst_insert(bst_node_t **root, int data) {
    if (*root == NULL) {
        *root = bst_create_node(data);
    } else if (data < (*root)->data) {
        bst_insert(&(*root)->left, data);
    } else {
        bst_insert(&(*root)->right, data);
    }
}

void bst_inorder(bst_node_t *root) {
    if (root == NULL) {
        return;
    }
    bst_inorder(root->left);
    printf("%d ", root->data);
    bst_inorder(root->right);
}

int bst_search(bst_node_t *root, int data) {
    if (root == NULL) {
        return 0;
    } else if (root->data == data) {
        return 1;
    } else if (data < root->data) {
        return bst_search(root->left, data);
    } else {
        return bst_search(root->right, data);
    }
}

int main() {
    bst_node_t *root = NULL;
    int data[] = {10, 5, 15, 2, 7, 12, 20};
    for (int i = 0; i < 7; i++) {
        bst_insert(&root, data[i]);
    }

    bst_inorder(root);
    printf("\n");

    int search_data = 15;
    if (bst_search(root, search_data)) {
        printf("%d found in the binary search tree.\n", search_data);
    } else {
        printf("%d not found in the binary search tree.\n", search_data);
    }

    return 0;
}