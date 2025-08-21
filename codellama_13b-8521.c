//Code Llama-13B DATASET v1.0 Category: Binary search trees ; Style: brave
/*
 * A unique C Binary search tree example program in a brave style.
 *
 * Author: [Your Name]
 * Date: [Date]
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * A node in a binary search tree.
 */
struct node {
    int data;
    struct node *left;
    struct node *right;
};

/*
 * A binary search tree.
 */
struct bst {
    struct node *root;
};

/*
 * Creates a new node with the given data and links it to the
 * left and right children.
 */
struct node *create_node(int data, struct node *left, struct node *right) {
    struct node *node = malloc(sizeof(struct node));
    node->data = data;
    node->left = left;
    node->right = right;
    return node;
}

/*
 * Inserts a new node into the binary search tree.
 */
void insert(struct bst *bst, int data) {
    if (bst->root == NULL) {
        bst->root = create_node(data, NULL, NULL);
        return;
    }

    struct node *node = bst->root;
    while (1) {
        if (data < node->data) {
            if (node->left == NULL) {
                node->left = create_node(data, NULL, NULL);
                return;
            } else {
                node = node->left;
            }
        } else if (data > node->data) {
            if (node->right == NULL) {
                node->right = create_node(data, NULL, NULL);
                return;
            } else {
                node = node->right;
            }
        } else {
            // data already exists in the tree
            return;
        }
    }
}

/*
 * Prints the binary search tree in a bracketed style.
 */
void print_bst(struct bst *bst) {
    if (bst->root == NULL) {
        printf("[NULL]\n");
        return;
    }

    struct node *node = bst->root;
    printf("[");
    while (1) {
        if (node == NULL) {
            printf("NULL");
        } else {
            printf("%d", node->data);
        }

        if (node->left != NULL) {
            printf(" < ");
            node = node->left;
        } else if (node->right != NULL) {
            printf(" > ");
            node = node->right;
        } else {
            printf("]");
            return;
        }
    }
}

int main() {
    struct bst bst;
    bst.root = NULL;

    insert(&bst, 5);
    insert(&bst, 2);
    insert(&bst, 10);
    insert(&bst, 3);
    insert(&bst, 15);
    insert(&bst, 8);
    insert(&bst, 12);
    insert(&bst, 17);

    print_bst(&bst);

    return 0;
}