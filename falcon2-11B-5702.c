//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: thoughtful
#include <stdio.h>

struct TreeNode {
    int key;
    struct TreeNode *left, *right;
};

struct TreeNode* create_node(int data) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    node->key = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insert(struct TreeNode* node, int data) {
    if (node == NULL) {
        return;
    }

    if (data < node->key) {
        if (node->left == NULL) {
            node->left = create_node(data);
        }
        else {
            insert(node->left, data);
        }
    }
    else if (data > node->key) {
        if (node->right == NULL) {
            node->right = create_node(data);
        }
        else {
            insert(node->right, data);
        }
    }
}

void inorder_traversal(struct TreeNode* node) {
    if (node == NULL) {
        return;
    }

    inorder_traversal(node->left);
    printf("%d ", node->key);
    inorder_traversal(node->right);
}

int main() {
    struct TreeNode* root = NULL;
    insert(root, 50);
    insert(root, 30);
    insert(root, 20);
    insert(root, 40);
    insert(root, 70);
    insert(root, 60);
    insert(root, 80);
    printf("Inorder Traversal of the BST is:\n");
    inorder_traversal(root);
    return 0;
}