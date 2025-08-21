//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

void insert(struct Node** root, int data) {
    if (*root == NULL) {
        *root = (struct Node*)malloc(sizeof(struct Node));
        (*root)->data = data;
        (*root)->left = NULL;
        (*root)->right = NULL;
    } else {
        struct Node* current = *root;
        while (current!= NULL) {
            if (current->data > data) {
                if (current->left == NULL) {
                    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
                    newNode->data = data;
                    newNode->left = NULL;
                    newNode->right = NULL;
                    current->left = newNode;
                    break;
                } else {
                    current = current->left;
                }
            } else if (current->data < data) {
                if (current->right == NULL) {
                    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
                    newNode->data = data;
                    newNode->left = NULL;
                    newNode->right = NULL;
                    current->right = newNode;
                    break;
                } else {
                    current = current->right;
                }
            }
        }
    }
}

void inorder(struct Node* node) {
    if (node!= NULL) {
        inorder(node->left);
        printf("%d ", node->data);
        inorder(node->right);
    }
}

int main() {
    struct Node* root = NULL;
    insert(&root, 5);
    insert(&root, 3);
    insert(&root, 1);
    insert(&root, 7);
    insert(&root, 2);
    insert(&root, 4);
    insert(&root, 6);
    insert(&root, 8);
    insert(&root, 9);
    inorder(root);
    return 0;
}