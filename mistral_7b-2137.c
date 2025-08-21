//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int key) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insertNode(Node* root, int key) {
    if (root == NULL) {
        root = createNode(key);
    } else if (key < root->key) {
        root->left = insertNode(root->left, key);
    } else {
        root->right = insertNode(root->right, key);
    }

    return root;
}

bool searchBinaryTree(Node* root, int key) {
    if (root == NULL) {
        printf("Key %d not found in the tree.\n", key);
        return false;
    }

    if (key < root->key) {
        return searchBinaryTree(root->left, key);
    } else if (key > root->key) {
        return searchBinaryTree(root->right, key);
    } else {
        printf("Key %d found in the tree.\n", key);
        return true;
    }
}

void inOrderTraversal(Node* root) {
    if (root != NULL) {
        inOrderTraversal(root->left);
        printf("%d ", root->key);
        inOrderTraversal(root->right);
    }
}

int main(void) {
    int arr[] = { 50, 30, 20, 40, 70, 60, 80 };
    int size = sizeof(arr) / sizeof(arr[0]);
    Node* root = NULL;

    printf("Initial array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (int i = 0; i < size; i++) {
        root = insertNode(root, arr[i]);
    }

    printf("Sorted array after insertion into the binary tree: ");
    inOrderTraversal(root);
    printf("\n");

    int searchKey;
    printf("Enter the key to search: ");
    scanf("%d", &searchKey);

    searchBinaryTree(root, searchKey);

    return 0;
}