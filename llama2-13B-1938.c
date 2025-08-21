//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_SIZE 1024
#define MAX_TREE_SIZE 1024

typedef struct node {
    int key;
    struct node *left;
    struct node *right;
} Node;

typedef struct tree {
    Node *root;
} Tree;

void insert(Tree *tree, int key) {
    Node *new_node = malloc(sizeof(Node));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;

    if (tree->root == NULL) {
        tree->root = new_node;
    } else {
        insert_node(tree->root, new_node);
    }
}

void insert_node(Node *root, Node *new_node) {
    if (root == NULL) {
        return;
    }

    if (new_node->key < root->key) {
        if (root->left == NULL) {
            root->left = new_node;
        } else {
            insert_node(root->left, new_node);
        }
    } else if (new_node->key > root->key) {
        if (root->right == NULL) {
            root->right = new_node;
        } else {
            insert_node(root->right, new_node);
        }
    }
}

int search(Tree *tree, int key) {
    Node *current = tree->root;

    while (current != NULL) {
        if (current->key == key) {
            return 1;
        }

        if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return 0;
}

int main() {
    Tree *tree = malloc(sizeof(Tree));
    tree->root = NULL;

    int key;
    while (scanf("%d", &key) == 1) {
        insert(tree, key);
    }

    int found = 0;
    for (int i = 0; i < 10; i++) {
        found = search(tree, i);
        if (found) {
            printf("Found %d\n", i);
        } else {
            printf("Not found %d\n", i);
        }
    }

    return 0;
}