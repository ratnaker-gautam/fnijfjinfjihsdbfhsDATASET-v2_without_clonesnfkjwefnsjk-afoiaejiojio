//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key;
    struct Node *left, *right;
};

struct Node* newNode(int key) {
    struct Node* node = (struct Node*) malloc(sizeof(struct Node));
    node->key = key;
    node->left = node->right = NULL;
    return node;
}

void insert(struct Node* node, int key) {
    if (node == NULL) {
        return;
    }
    if (key < node->key) {
        if (node->left!= NULL) {
            insert(node->left, key);
        } else {
            node->left = newNode(key);
        }
    } else {
        if (node->right!= NULL) {
            insert(node->right, key);
        } else {
            node->right = newNode(key);
        }
    }
}

void inorder(struct Node* node) {
    if (node!= NULL) {
        inorder(node->left);
        printf("%d ", node->key);
        inorder(node->right);
    }
}

int main() {
    struct Node* root = NULL;
    insert(root, 50);
    insert(root, 30);
    insert(root, 20);
    insert(root, 40);
    insert(root, 70);
    insert(root, 60);
    insert(root, 80);

    printf("Inorder traversal: ");
    inorder(root);
    printf("\n");

    return 0;
}