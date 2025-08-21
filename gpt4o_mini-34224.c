//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

// Definition of a Node for the Binary Search Tree
typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node *left;
    struct Node *right;
} Node;

// Function to create a new node
Node* createNode(const char *name) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode) {
        strncpy(newNode->name, name, MAX_NAME_LENGTH);
        newNode->name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null-termination
        newNode->left = newNode->right = NULL;
    }
    return newNode;
}

// Function to insert a node in Binary Search Tree
Node* insert(Node *root, const char *name) {
    if (root == NULL) {
        return createNode(name);
    }
    if (strcmp(name, root->name) < 0) {
        root->left = insert(root->left, name);
    } else if (strcmp(name, root->name) > 0) {
        root->right = insert(root->right, name);
    }
    return root;
}

// Function to perform in-order traversal and visualize the BST
void inOrder(Node *root, int space) {
    if (root == NULL) {
        return;
    }
    
    // Increase distance between levels
    space += 4;
    
    // Process the right child first
    inOrder(root->right, space);
    
    // Print current node after space count
    printf("\n");
    for (int i = 4; i < space; i++) {
        printf(" ");
    }
    printf("%s\n", root->name);
    
    // Process the left child
    inOrder(root->left, space);
}

// Function to free the memory of the BST
void freeTree(Node *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Main function to demonstrate the BST and its visualization
int main() {
    Node *root = NULL;
    char names[][MAX_NAME_LENGTH] = {
        "Alice", "Bob", "Charlie", "Diana", "Eve", 
        "Frank", "Grace", "Hank", "Ivy", "Jack"
    };

    // Insert names into the Binary Search Tree
    for (int i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        root = insert(root, names[i]);
    }

    // Visualize the Binary Search Tree
    printf("Binary Search Tree Visualization:\n");
    inOrder(root, 0);
    
    // Free allocated memory for the BST
    freeTree(root);
    
    return 0;
}