//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: irregular
// Irregular Geometric Algorithm: Fractal Forest

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DEPTH 5
#define MAX_LEAF_SIZE 50
#define NODE_SIZE 10

typedef struct node {
    int depth;
    int x, y;
    int size;
    struct node *left, *right;
} node_t;

node_t *root;

void create_tree(int x, int y, int depth) {
    if (depth == MAX_DEPTH) {
        return;
    }

    node_t *node = (node_t *)malloc(sizeof(node_t));
    node->depth = depth;
    node->x = x;
    node->y = y;
    node->size = NODE_SIZE;
    node->left = NULL;
    node->right = NULL;

    if (depth == 0) {
        root = node;
    } else {
        create_tree(x - NODE_SIZE / 2, y, depth - 1);
        create_tree(x + NODE_SIZE / 2, y, depth - 1);
    }
}

void draw_tree(node_t *node) {
    if (node == NULL) {
        return;
    }

    int x = node->x;
    int y = node->y;
    int size = node->size;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i == 0 || j == 0 || i == size - 1 || j == size - 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    draw_tree(node->left);
    draw_tree(node->right);
}

int main() {
    root = NULL;
    create_tree(100, 100, MAX_DEPTH);
    draw_tree(root);
    return 0;
}