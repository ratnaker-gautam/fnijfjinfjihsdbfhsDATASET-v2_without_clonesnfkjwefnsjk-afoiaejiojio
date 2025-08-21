//Code Llama-13B DATASET v1.0 Category: Binary search trees ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* createNode(int data) {
    struct Node* node = malloc(sizeof(struct Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct Node* insertNode(struct Node* root, int data) {
    if (root == NULL) {
        root = createNode(data);
    } else if (data < root->data) {
        root->left = insertNode(root->left, data);
    } else {
        root->right = insertNode(root->right, data);
    }
    return root;
}

struct Node* searchNode(struct Node* root, int data) {
    if (root == NULL) {
        return NULL;
    } else if (root->data == data) {
        return root;
    } else if (data < root->data) {
        return searchNode(root->left, data);
    } else {
        return searchNode(root->right, data);
    }
}

struct Node* deleteNode(struct Node* root, int data) {
    if (root == NULL) {
        return root;
    } else if (root->data == data) {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        } else if (root->left == NULL) {
            struct Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Node* temp = root->left;
            free(root);
            return temp;
        }
    } else if (data < root->data) {
        root->left = deleteNode(root->left, data);
    } else {
        root->right = deleteNode(root->right, data);
    }
    return root;
}

int main() {
    struct Node* root = NULL;
    root = insertNode(root, 5);
    root = insertNode(root, 3);
    root = insertNode(root, 7);
    root = insertNode(root, 2);
    root = insertNode(root, 4);
    root = insertNode(root, 6);

    printf("Inorder traversal of the constructed tree is:\n");
    inorderTraversal(root);

    printf("\nSearching for node with data = 4:\n");
    struct Node* node = searchNode(root, 4);
    if (node == NULL) {
        printf("Node not found!\n");
    } else {
        printf("Node found with data = %d\n", node->data);
    }

    printf("\nDeleting node with data = 4:\n");
    root = deleteNode(root, 4);

    printf("Inorder traversal of the modified tree is:\n");
    inorderTraversal(root);

    return 0;
}

void inorderTraversal(struct Node* root) {
    if (root == NULL) {
        return;
    }
    inorderTraversal(root->left);
    printf("%d ", root->data);
    inorderTraversal(root->right);
}