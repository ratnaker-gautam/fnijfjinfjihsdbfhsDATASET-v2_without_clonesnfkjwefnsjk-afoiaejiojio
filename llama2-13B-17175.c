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
    Node *new_node = (Node *)malloc(MAX_NODE_SIZE);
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
    if (root->key > new_node->key) {
        if (root->left == NULL) {
            root->left = new_node;
        } else {
            insert_node(root->left, new_node);
        }
    } else if (root->key < new_node->key) {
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
            return current->key;
        } else if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return -1;
}

void print_tree(Tree *tree) {
    Node *current = tree->root;

    while (current != NULL) {
        printf("%d ", current->key);
        current = current->left != NULL ? current->left : current->right;
    }

    printf("\n");
}

int main() {
    Tree *tree = (Tree *)malloc(MAX_TREE_SIZE);

    insert(tree, 1);
    insert(tree, 2);
    insert(tree, 3);
    insert(tree, 4);
    insert(tree, 5);

    printf("Tree: ");
    print_tree(tree);

    int found = search(tree, 3);
    if (found != -1) {
        printf("Found %d\n", found);
    } else {
        printf("Not found\n");
    }

    return 0;
}