//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for the nodes in the binary search tree
typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

// Function to insert a new node with the given data into the binary search tree
Node* insert(Node* root, int data) {
    if (root == NULL) {
        return (Node*)malloc(sizeof(Node));
    }
    if (data < root->data) {
        root->left = insert(root->left, data);
    } else {
        root->right = insert(root->right, data);
    }
    return root;
}

// Function to search for a given data in the binary search tree
Node* search(Node* root, int data) {
    if (root == NULL || root->data == data) {
        return root;
    }
    if (data < root->data) {
        return search(root->left, data);
    } else {
        return search(root->right, data);
    }
}

// Function to delete a node with the given data from the binary search tree
Node* deleteNode(Node* root, int data) {
    if (root == NULL) {
        return root;
    }
    if (data < root->data) {
        root->left = deleteNode(root->left, data);
    } else if (data > root->data) {
        root->right = deleteNode(root->right, data);
    } else {
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }
        Node* temp = root->right;
        while (temp->left!= NULL) {
            temp = temp->left;
        }
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

// Function to print the nodes in the binary search tree inorder traversal
void inorderTraversal(Node* root) {
    if (root == NULL) {
        return;
    }
    inorderTraversal(root->left);
    printf("%d ", root->data);
    inorderTraversal(root->right);
}

int main() {
    // Create a binary search tree with the following structure
    Node* root = NULL;
    root = insert(root, 20);
    root = insert(root, 8);
    root = insert(root, 4);
    root = insert(root, 12);
    root = insert(root, 22);
    root = insert(root, 10);
    root = insert(root, 14);

    // Print the nodes in the binary search tree inorder traversal
    printf("Inorder traversal of the binary search tree: ");
    inorderTraversal(root);
    printf("\n");

    // Search for a given data in the binary search tree
    int data = 12;
    Node* searchedNode = search(root, data);
    if (searchedNode == NULL) {
        printf("Data %d is not present in the binary search tree.\n", data);
    } else {
        printf("Data %d is present in the binary search tree.\n", data);
    }

    // Delete a node with the given data from the binary search tree
    int dataToDelete = 22;
    root = deleteNode(root, dataToDelete);

    // Print the nodes in the binary search tree inorder traversal after deleting a node
    printf("Inorder traversal of the binary search tree after deleting a node: ");
    inorderTraversal(root);
    printf("\n");

    return 0;
}