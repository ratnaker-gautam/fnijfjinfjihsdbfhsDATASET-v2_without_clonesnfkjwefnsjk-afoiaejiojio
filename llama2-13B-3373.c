//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_SIZE 1024
#define MAX_TREE_SIZE 1000

typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} Node;

typedef struct tree {
    Node *root;
} Tree;

void insert(Tree *tree, int data) {
    Node *new_node = (Node *) malloc(sizeof(Node));
    new_node->data = data;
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

    if (new_node->data < root->data) {
        if (root->left == NULL) {
            root->left = new_node;
        } else {
            insert_node(root->left, new_node);
        }
    } else {
        if (root->right == NULL) {
            root->right = new_node;
        } else {
            insert_node(root->right, new_node);
        }
    }
}

int search(Tree *tree, int data) {
    Node *current = tree->root;

    while (current != NULL) {
        if (current->data == data) {
            return 1;
        }

        if (data < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return 0;
}

int main() {
    Tree *tree = (Tree *) malloc(sizeof(Tree));
    int data;

    while (1) {
        printf("Enter a number (0 to exit): ");
        scanf("%d", &data);

        if (data == 0) {
            break;
        }

        insert(tree, data);
    }

    printf("Is %d in the tree? (1 for yes, 0 for no): ", data);
    if (search(tree, data)) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }

    return 0;
}