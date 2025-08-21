//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_SIZE 1024
#define MAX_TREE_SIZE 1024*1024

typedef struct node {
    int key;
    struct node *left;
    struct node *right;
    struct node *parent;
} node_t;

typedef struct tree {
    node_t *root;
    int size;
} tree_t;

void init_tree(tree_t *tree) {
    tree->root = NULL;
    tree->size = 0;
}

void insert_node(tree_t *tree, int key) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->parent = NULL;

    if (tree->root == NULL) {
        tree->root = new_node;
    } else {
        insert_node_rec(tree->root, new_node);
    }

    tree->size++;
}

void insert_node_rec(node_t *node, node_t *new_node) {
    if (node->key > new_node->key) {
        if (node->left == NULL) {
            node->left = new_node;
        } else {
            insert_node_rec(node->left, new_node);
        }
    } else if (node->key < new_node->key) {
        if (node->right == NULL) {
            node->right = new_node;
        } else {
            insert_node_rec(node->right, new_node);
        }
    }
}

int search_node(tree_t *tree, int key) {
    node_t *node = tree->root;
    while (node != NULL) {
        if (node->key == key) {
            return 1;
        } else if (key < node->key) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return 0;
}

void traverse_tree(tree_t *tree) {
    node_t *node = tree->root;
    while (node != NULL) {
        printf("%d ", node->key);
        if (node->left != NULL) {
            traverse_tree(node->left);
        }
        if (node->right != NULL) {
            traverse_tree(node->right);
        }
        node = node->parent;
    }
    printf("\n");
}

int main() {
    tree_t *tree = malloc(sizeof(tree_t));
    init_tree(tree);

    for (int i = 0; i < 10; i++) {
        int key = rand() % 100;
        insert_node(tree, key);
    }

    if (search_node(tree, 50)) {
        printf("Found node with key 50\n");
    } else {
        printf("Did not find node with key 50\n");
    }

    traverse_tree(tree);

    return 0;
}