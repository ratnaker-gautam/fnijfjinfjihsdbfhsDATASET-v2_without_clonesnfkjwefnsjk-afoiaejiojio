//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>

typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} node_t;

typedef struct tree {
    node_t *root;
    pthread_mutex_t lock;
} tree_t;

tree_t *tree_create() {
    tree_t *tree = malloc(sizeof(tree_t));
    if (!tree) {
        return NULL;
    }
    tree->root = NULL;
    pthread_mutex_init(&tree->lock, NULL);
    return tree;
}

void tree_destroy(tree_t *tree) {
    if (!tree) {
        return;
    }
    pthread_mutex_destroy(&tree->lock);
    free(tree);
}

int tree_insert(tree_t *tree, int data) {
    if (!tree) {
        return -1;
    }
    pthread_mutex_lock(&tree->lock);
    node_t *new_node = malloc(sizeof(node_t));
    if (!new_node) {
        pthread_mutex_unlock(&tree->lock);
        return -1;
    }
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    if (!tree->root) {
        tree->root = new_node;
        pthread_mutex_unlock(&tree->lock);
        return 0;
    }
    node_t *current = tree->root;
    while (1) {
        if (data < current->data) {
            if (!current->left) {
                current->left = new_node;
                pthread_mutex_unlock(&tree->lock);
                return 0;
            }
            current = current->left;
        } else if (data > current->data) {
            if (!current->right) {
                current->right = new_node;
                pthread_mutex_unlock(&tree->lock);
                return 0;
            }
            current = current->right;
        } else {
            pthread_mutex_unlock(&tree->lock);
            return -1;
        }
    }
}

int tree_search(tree_t *tree, int data) {
    if (!tree) {
        return -1;
    }
    pthread_mutex_lock(&tree->lock);
    node_t *current = tree->root;
    while (current) {
        if (data < current->data) {
            current = current->left;
        } else if (data > current->data) {
            current = current->right;
        } else {
            pthread_mutex_unlock(&tree->lock);
            return 0;
        }
    }
    pthread_mutex_unlock(&tree->lock);
    return -1;
}

void tree_print(tree_t *tree) {
    if (!tree) {
        return;
    }
    pthread_mutex_lock(&tree->lock);
    node_t *current = tree->root;
    while (current) {
        printf("%d ", current->data);
        current = current->left;
    }
    printf("\n");
    pthread_mutex_unlock(&tree->lock);
}

void tree_destroy_nodes(node_t *node) {
    if (!node) {
        return;
    }
    tree_destroy_nodes(node->left);
    tree_destroy_nodes(node->right);
    free(node);
}

void tree_destroy_all(tree_t *tree) {
    if (!tree) {
        return;
    }
    pthread_mutex_lock(&tree->lock);
    tree_destroy_nodes(tree->root);
    tree->root = NULL;
    pthread_mutex_unlock(&tree->lock);
}

int main() {
    tree_t *tree = tree_create();
    if (!tree) {
        return -1;
    }
    int data[] = {10, 5, 15, 3, 7, 12, 17, 1, 4, 6, 8, 9, 11, 13, 14, 16, 18, 19, 20};
    for (int i = 0; i < sizeof(data) / sizeof(data[0]); i++) {
        if (tree_insert(tree, data[i]) != 0) {
            printf("Error inserting %d\n", data[i]);
            tree_destroy_all(tree);
            tree_destroy(tree);
            return -1;
        }
    }
    tree_print(tree);
    for (int i = 0; i < sizeof(data) / sizeof(data[0]); i++) {
        if (tree_search(tree, data[i]) != 0) {
            printf("Error searching %d\n", data[i]);
            tree_destroy_all(tree);
            tree_destroy(tree);
            return -1;
        }
    }
    tree_destroy_all(tree);
    tree_destroy(tree);
    return 0;
}