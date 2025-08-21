//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: systematic
#include <stdio.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

void insert(struct Node** root, int key) {
    if (*root == NULL) {
        *root = (struct Node*)malloc(sizeof(struct Node));
        (*root)->data = key;
        (*root)->left = NULL;
        (*root)->right = NULL;
    } else {
        if (key < (*root)->data) {
            if ((*root)->left == NULL) {
                (*root)->left = (struct Node*)malloc(sizeof(struct Node));
                (*root)->left->data = key;
                (*root)->left->left = NULL;
                (*root)->left->right = NULL;
            } else {
                insert((*root)->left, key);
            }
        } else if (key > (*root)->data) {
            if ((*root)->right == NULL) {
                (*root)->right = (struct Node*)malloc(sizeof(struct Node));
                (*root)->right->data = key;
                (*root)->right->left = NULL;
                (*root)->right->right = NULL;
            } else {
                insert((*root)->right, key);
            }
        }
    }
}

int main() {
    struct Node* root = NULL;
    insert(&root, 50);
    insert(&root, 30);
    insert(&root, 20);
    insert(&root, 40);
    insert(&root, 70);
    insert(&root, 60);
    insert(&root, 80);
    insert(&root, 90);

    printf("Preorder traversal of BST: ");
    preorderTraversal(root);

    return 0;
}

void preorderTraversal(struct Node* node) {
    if (node!= NULL) {
        printf("%d ", node->data);
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }
}