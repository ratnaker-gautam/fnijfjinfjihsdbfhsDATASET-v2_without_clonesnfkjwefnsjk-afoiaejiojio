//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: secure
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 1024
#define MAX_KEY_LEN 32

typedef struct node {
    int key;
    struct node *left;
    struct node *right;
} node_t;

node_t *root = NULL;

void insert(int key) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;

    if (root == NULL) {
        root = new_node;
    } else {
        insert_node(root, new_node);
    }
}

void insert_node(node_t *root, node_t *new_node) {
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

int search(int key) {
    node_t *current = root;

    while (current != NULL) {
        if (current->key == key) {
            return 1;
        } else if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return 0;
}

void traverse() {
    node_t *current = root;

    while (current != NULL) {
        printf("%d ", current->key);

        if (current->left != NULL) {
            traverse();
        }

        if (current->right != NULL) {
            traverse();
        }

        current = current->left;
    }

    printf("\n");
}

int main() {
    insert(5);
    insert(2);
    insert(8);
    insert(3);
    insert(9);
    insert(1);

    traverse();

    return 0;
}