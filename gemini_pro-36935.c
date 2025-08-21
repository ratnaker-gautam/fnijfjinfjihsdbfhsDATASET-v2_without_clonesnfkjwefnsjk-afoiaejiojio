//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

typedef struct bst_node_t {
    int data;
    struct bst_node_t *left;
    struct bst_node_t *right;
} bst_node_t;

bst_node_t *create_bst_node(int data) {
    bst_node_t *node = malloc(sizeof(bst_node_t));
    if (node == NULL) {
        fprintf(stderr, "Error: malloc failed\n");
        return NULL;
    }
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insert_bst_node(bst_node_t **root, int data) {
    if (*root == NULL) {
        *root = create_bst_node(data);
    } else if (data < (*root)->data) {
        insert_bst_node(&(*root)->left, data);
    } else {
        insert_bst_node(&(*root)->right, data);
    }
}

bst_node_t *search_bst_node(bst_node_t *root, int data) {
    if (root == NULL) {
        return NULL;
    } else if (root->data == data) {
        return root;
    } else if (data < root->data) {
        return search_bst_node(root->left, data);
    } else {
        return search_bst_node(root->right, data);
    }
}

void print_bst_node(bst_node_t *root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    print_bst_node(root->left);
    print_bst_node(root->right);
}

void free_bst_node(bst_node_t *root) {
    if (root == NULL) {
        return;
    }
    free_bst_node(root->left);
    free_bst_node(root->right);
    free(root);
}

int main() {
    bst_node_t *root = NULL;
    insert_bst_node(&root, 10);
    insert_bst_node(&root, 5);
    insert_bst_node(&root, 15);
    insert_bst_node(&root, 2);
    insert_bst_node(&root, 7);
    insert_bst_node(&root, 12);
    insert_bst_node(&root, 20);

    bst_node_t *node = search_bst_node(root, 7);
    if (node != NULL) {
        printf("Found node with data: %d\n", node->data);
    } else {
        printf("Node not found\n");
    }

    print_bst_node(root);
    printf("\n");

    free_bst_node(root);
    return 0;
}