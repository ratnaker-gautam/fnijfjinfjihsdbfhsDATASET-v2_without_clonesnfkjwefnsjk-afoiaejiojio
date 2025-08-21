//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <assert.h>
#include <stdbool.h>

#define MAX_DEPTH 5
#define MAX_MSG_LEN 1024

typedef struct node_t {
    char *msg;
    size_t len;
    struct node_t *left;
    struct node_t *right;
} node_t;

typedef struct tree_t {
    node_t *root;
    size_t num_nodes;
} tree_t;

void insert_node(tree_t *tree, char *msg, size_t len) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->msg = msg;
    new_node->len = len;
    new_node->left = NULL;
    new_node->right = NULL;

    if (tree->root == NULL) {
        tree->root = new_node;
    } else {
        insert_node_rec(tree->root, new_node);
    }

    tree->num_nodes++;
}

void insert_node_rec(node_t *node, node_t *new_node) {
    if (node->left == NULL) {
        node->left = new_node;
    } else {
        insert_node_rec(node->left, new_node);
    }
}

void traverse_tree(tree_t *tree) {
    traverse_node_rec(tree->root, NULL);
}

void traverse_node_rec(node_t *node, char *prefix) {
    if (node == NULL) {
        return;
    }

    printf("%s%s", prefix, node->msg);

    if (node->left != NULL) {
        traverse_node_rec(node->left, prefix);
    }

    if (node->right != NULL) {
        traverse_node_rec(node->right, prefix);
    }
}

int main() {
    tree_t *tree = (tree_t *)malloc(sizeof(tree_t));
    char *msgs[] = {"Hello", "World", "Hello", "Again", "Goodbye"};
    size_t len[] = {5, 5, 8, 8, 6};
    int i;

    for (i = 0; i < sizeof(msgs) / sizeof(char *); i++) {
        insert_node(tree, msgs[i], len[i]);
    }

    traverse_tree(tree);

    free(tree);

    return 0;
}