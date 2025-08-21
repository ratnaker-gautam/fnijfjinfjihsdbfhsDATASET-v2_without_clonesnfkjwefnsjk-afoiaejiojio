//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 1000
#define M 100

struct node {
    int data;
    struct node* left, *right;
};

struct tree {
    struct node* root;
};

void insert(struct tree* t, int data) {
    struct node* new_node = malloc(sizeof(struct node));
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;

    if (t->root == NULL) {
        t->root = new_node;
    } else {
        insert_node(t->root, new_node);
    }
}

void insert_node(struct node* parent, struct node* new_node) {
    if (parent == NULL) {
        return;
    }

    if (new_node->data < parent->data) {
        parent->left = new_node;
        return;
    } else if (new_node->data > parent->data) {
        parent->right = new_node;
        return;
    }

    // Recursively insert node
    insert_node(parent->left, new_node);
}

void search(struct tree* t, int data) {
    struct node* current = t->root;

    while (current != NULL) {
        if (data < current->data) {
            current = current->left;
        } else if (data > current->data) {
            current = current->right;
        } else {
            return;
        }
    }

    return;
}

int main() {
    struct tree* t = malloc(sizeof(struct tree));
    int data[M];
    for (int i = 0; i < M; i++) {
        data[i] = i + 1;
        insert(t, data[i]);
    }

    for (int i = 0; i < M; i++) {
        search(t, data[i]);
    }

    return 0;
}