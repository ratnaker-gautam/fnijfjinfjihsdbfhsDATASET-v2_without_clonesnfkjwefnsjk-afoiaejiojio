//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: recursive
#include <stdio.h>
#include <sys/sysinfo.h>
#include <unistd.h>

#define MAX_LEVEL 5

struct node {
    int ram_usage;
    int level;
    struct node *left, *right;
};

struct node *root;

void init_tree(void) {
    root = NULL;
}

void insert_node(int ram_usage) {
    struct node *new_node = malloc(sizeof(struct node));
    new_node->ram_usage = ram_usage;
    new_node->level = 0;
    if (root == NULL) {
        root = new_node;
    } else {
        insert_node_rec(root, new_node);
    }
}

void insert_node_rec(struct node *parent, struct node *new_node) {
    if (parent->left == NULL) {
        parent->left = new_node;
    } else {
        insert_node_rec(parent->left, new_node);
    }
}

void print_tree(struct node *node) {
    if (node == NULL) {
        return;
    }
    print_tree_rec(node);
}

void print_tree_rec(struct node *node) {
    if (node->left != NULL) {
        print_tree_rec(node->left);
    }
    printf("-%d ", node->ram_usage);
    if (node->right != NULL) {
        print_tree_rec(node->right);
    }
}

int main(void) {
    init_tree();

    insert_node(10);
    insert_node(20);
    insert_node(30);
    insert_node(40);
    insert_node(50);

    print_tree(root);

    return 0;
}