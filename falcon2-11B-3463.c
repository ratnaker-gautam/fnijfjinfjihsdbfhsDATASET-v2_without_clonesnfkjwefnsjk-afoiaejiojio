//Falcon2-11B DATASET v1.0 Category: Graph representation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Define the type of a node in the binary tree
typedef struct node {
    int data;
    struct node* left;
    struct node* right;
} Node;

// Function to insert a new node at the end of the tree
Node* insertEnd(Node* root, int data) {
    if (root == NULL) {
        root = (Node*) malloc(sizeof(Node));
        root->data = data;
        return root;
    }

    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;

    if (root->data < data) {
        root->right = newNode;
    } else {
        root->left = newNode;
    }

    return root;
}

// Function to insert a new node with a given parent
Node* insertWithParent(Node* parent, int data) {
    if (parent == NULL) {
        return NULL;
    }

    if (parent->data == data) {
        parent->data = data;
        return parent;
    }

    if (parent->data < data) {
        parent->right = insertWithParent(parent->right, data);
    } else {
        parent->left = insertWithParent(parent->left, data);
    }

    return parent;
}

// Function to delete a node from the tree
void deleteNode(Node* node) {
    if (node == NULL) {
        return;
    }

    if (node->left == NULL && node->right == NULL) {
        free(node);
        return;
    }

    if (node->left == NULL) {
        Node* temp = node->right;
        free(node);
        return;
    }

    if (node->right == NULL) {
        Node* temp = node->left;
        free(node);
        return;
    }

    Node* temp = node->left;
    while (temp->right!= NULL) {
        temp = temp->right;
    }

    Node* temp2 = temp->left;
    free(temp);
    temp2->right = NULL;
    temp2->left = node->left;
    free(node);
}

// Main function to initialize a tree, insert nodes, delete nodes, and print the tree
int main() {
    Node* root = NULL;

    root = insertEnd(root, 50);
    insertEnd(root, 30);
    insertEnd(root, 20);
    insertEnd(root, 40);
    insertEnd(root, 70);
    insertEnd(root, 60);
    insertEnd(root, 80);
    insertEnd(root, 90);
    insertEnd(root, 100);

    printf("Inserted nodes: ");
    printTree(root);

    deleteNode(root);
    printf("\nDeleted node: ");
    printTree(root);

    return 0;
}

// Function to print the tree in pre-order traversal
void printTree(Node* root) {
    if (root == NULL) {
        return;
    }

    printf("%d ", root->data);
    printTree(root->left);
    printTree(root->right);
}