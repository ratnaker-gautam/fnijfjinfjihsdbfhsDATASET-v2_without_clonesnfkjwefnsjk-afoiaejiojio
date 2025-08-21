//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_KEYS 100

typedef struct node {
    int key;
    struct node *left, *right;
} Node;

typedef struct bst {
    Node *root;
    int size;
} BST;

BST* init_bst(void) {
    BST* bst = malloc(sizeof(BST));
    bst->root = NULL;
    bst->size = 0;
    return bst;
}

void insert_bst(BST* bst, int key) {
    Node* new_node = malloc(sizeof(Node));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;

    if (bst->root == NULL) {
        bst->root = new_node;
    } else {
        insert_node(bst->root, new_node);
    }

    bst->size++;
}

void insert_node(Node* parent, Node* new_node) {
    if (parent == NULL) {
        return;
    }

    if (new_node->key < parent->key) {
        parent->left = new_node;
    } else {
        parent->right = new_node;
    }

    parent = new_node;
}

int search_bst(BST* bst, int key) {
    Node* current = bst->root;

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

int main(void) {
    BST* bst = init_bst();

    for (int i = 0; i < MAX_KEYS; i++) {
        int key = rand() % 100;
        insert_bst(bst, key);
    }

    for (int i = 0; i < MAX_KEYS; i++) {
        int key = rand() % 100;
        if (search_bst(bst, key)) {
            printf("Key found: %d\n", key);
        } else {
            printf("Key not found: %d\n", key);
        }
    }

    return 0;
}