//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 1000
#define MAX_KEY 100

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

typedef struct BinTree {
    Node *root;
} BinTree;

BinTree *createBinTree(void) {
    BinTree *t = malloc(sizeof(Node));
    t->root = NULL;
    return t;
}

void insert(BinTree *t, int key) {
    Node *n = malloc(sizeof(Node));
    n->key = key;
    n->left = n->right = NULL;

    if (t->root == NULL) {
        t->root = n;
    } else {
        insertNode(t->root, n);
    }
}

void insertNode(Node *parent, Node *n) {
    if (parent->key > n->key) {
        if (parent->left == NULL) {
            parent->left = n;
        } else {
            insertNode(parent->left, n);
        }
    } else {
        if (parent->right == NULL) {
            parent->right = n;
        } else {
            insertNode(parent->right, n);
        }
    }
}

int search(BinTree *t, int key) {
    if (t->root == NULL) {
        return -1;
    }

    Node *current = t->root;

    while (current != NULL) {
        if (current->key == key) {
            return current->key;
        }

        if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return -1;
}

void print(BinTree *t) {
    if (t->root == NULL) {
        printf("Empty tree\n");
        return;
    }

    printNode(t->root);
}

void printNode(Node *n) {
    if (n == NULL) {
        return;
    }

    printf("%d ", n->key);

    if (n->left != NULL) {
        printNode(n->left);
    }

    if (n->right != NULL) {
        printNode(n->right);
    }

    printf("\n");
}

int main(void) {
    BinTree *t = createBinTree();

    for (int i = 0; i < 10; i++) {
        insert(t, i);
    }

    print(t);

    int found = search(t, 5);
    if (found != -1) {
        printf("Found %d\n", found);
    } else {
        printf("Not found\n");
    }

    return 0;
}