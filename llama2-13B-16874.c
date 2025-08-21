//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definition of a Node
typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

// Definition of a Tree
typedef struct Tree {
    Node* root;
} Tree;

// Function to create a new Tree
Tree* newTree() {
    Tree* t = (Tree*) malloc(sizeof(struct Tree));
    t->root = NULL;
    return t;
}

// Function to insert a new Node into the Tree
void insertNode(Tree* t, int data) {
    Node* newNode = (Node*) malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;

    if (t->root == NULL) {
        t->root = newNode;
    } else {
        insertNodeRecursive(t, newNode, t->root);
    }
}

// Recursive function to insert a new Node into the Tree
void insertNodeRecursive(Tree* t, Node* newNode, Node* current) {
    if (current == NULL) {
        t->root = newNode;
    } else if (newNode->data < current->data) {
        current->left = newNode;
    } else {
        current->right = newNode;
    }

    if (newNode->left != NULL) {
        insertNodeRecursive(t, newNode->left, current->left);
    }

    if (newNode->right != NULL) {
        insertNodeRecursive(t, newNode->right, current->right);
    }
}

// Function to traverse the Tree
void traverse(Tree* t) {
    if (t->root != NULL) {
        traverseRecursive(t, t->root);
    }
}

// Recursive function to traverse the Tree
void traverseRecursive(Tree* t, Node* current) {
    if (current != NULL) {
        printf("%d ", current->data);
        traverseRecursive(t, current->left);
        traverseRecursive(t, current->right);
    }
}

int main() {
    Tree* t = newTree();
    insertNode(t, 1);
    insertNode(t, 2);
    insertNode(t, 3);
    insertNode(t, 4);
    insertNode(t, 5);

    traverse(t);

    return 0;
}