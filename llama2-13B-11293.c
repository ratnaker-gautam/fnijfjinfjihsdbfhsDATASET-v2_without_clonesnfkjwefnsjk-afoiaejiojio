//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_SIZE 1024
#define NODE_MAGIC 0xBAADF00D

struct node {
    int key;
    struct node *left, *right;
    unsigned int size;
};

struct tree {
    struct node *root;
    int num_nodes;
};

void insert(struct tree *t, int key) {
    struct node *n = malloc(MAX_NODE_SIZE);
    n->key = key;
    n->left = n->right = NULL;
    n->size = 1;

    if (t->root == NULL) {
        t->root = n;
    } else {
        struct node *cur = t->root;
        while (cur != NULL) {
            if (key < cur->key) {
                if (cur->left == NULL) {
                    cur->left = n;
                    break;
                } else {
                    insert(cur->left, key);
                }
            } else if (key > cur->key) {
                if (cur->right == NULL) {
                    cur->right = n;
                    break;
                } else {
                    insert(cur->right, key);
                }
            } else {
                // key already exists, do nothing
            }
            cur = cur->left;
        }
    }
    t->num_nodes++;
}

int search(struct tree *t, int key) {
    struct node *cur = t->root;
    while (cur != NULL) {
        if (key < cur->key) {
            cur = cur->left;
        } else if (key > cur->key) {
            cur = cur->right;
        } else {
            return 1; // key found
        }
    }
    return 0; // key not found
}

void traverse(struct tree *t) {
    struct node *cur = t->root;
    while (cur != NULL) {
        printf("%d ", cur->key);
        if (cur->left != NULL) {
            traverse(cur->left);
        }
        if (cur->right != NULL) {
            traverse(cur->right);
        }
        cur = cur->left;
    }
    printf("\n");
}

int main() {
    struct tree *t = malloc(MAX_NODE_SIZE);
    t->root = NULL;
    t->num_nodes = 0;

    insert(t, 5);
    insert(t, 2);
    insert(t, 8);
    insert(t, 3);
    insert(t, 1);
    insert(t, 6);

    printf("Binary Search Tree:\n");
    traverse(t);

    if (search(t, 5)) {
        printf("5 found\n");
    } else {
        printf("5 not found\n");
    }

    if (search(t, 2)) {
        printf("2 found\n");
    } else {
        printf("2 not found\n");
    }

    if (search(t, 8)) {
        printf("8 found\n");
    } else {
        printf("8 not found\n");
    }

    if (search(t, 3)) {
        printf("3 found\n");
    } else {
        printf("3 not found\n");
    }

    if (search(t, 1)) {
        printf("1 found\n");
    } else {
        printf("1 not found\n");
    }

    if (search(t, 6)) {
        printf("6 found\n");
    } else {
        printf("6 not found\n");
    }

    return 0;
}