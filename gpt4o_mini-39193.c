//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a node structure for a linked list
typedef struct Node {
    char data[256];
    struct Node* next;
} Node;

// Function prototypes
Node* createNode(const char* data);
void insertAtEnd(Node** head_ref, const char* new_data);
void displayList(Node* node);
void freeList(Node* node);

// Define a binary tree node structure
typedef struct TreeNode {
    char data[256];
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Function prototypes for tree operations
TreeNode* createTreeNode(const char* data);
TreeNode* insertInTree(TreeNode* node, const char* data);
void preOrder(TreeNode* root);
void freeTree(TreeNode* root);

// Main function
int main() {
    // Linked List Example
    Node* head = NULL;
    insertAtEnd(&head, "Node 1");
    insertAtEnd(&head, "Node 2");
    insertAtEnd(&head, "Node 3");

    printf("Linked List:\n");
    displayList(head);

    // Free linked list memory
    freeList(head);

    // Binary Tree Example
    TreeNode* root = NULL;
    root = insertInTree(root, "Root");
    root = insertInTree(root, "Left Child");
    root = insertInTree(root, "Right Child");
    root = insertInTree(root, "Left Left Child");
    root = insertInTree(root, "Right Right Child");

    printf("\nBinary Tree Pre-Order Traversal:\n");
    preOrder(root);
    
    // Free binary tree memory
    freeTree(root);
    
    return 0;
}

// Function definitions

// Create a new Node
Node* createNode(const char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode) {
        strncpy(newNode->data, data, sizeof(newNode->data));
        newNode->next = NULL;
    }
    return newNode;
}

// Insert a new Node at the end of the linked list
void insertAtEnd(Node** head_ref, const char* new_data) {
    Node* newNode = createNode(new_data);
    if (*head_ref == NULL) {
        *head_ref = newNode;
        return;
    }
    Node* last = *head_ref;
    while (last->next) {
        last = last->next;
    }
    last->next = newNode;
}

// Display the linked list
void displayList(Node* node) {
    while (node) {
        printf("%s -> ", node->data);
        node = node->next;
    }
    printf("NULL\n");
}

// Free the linked list memory
void freeList(Node* node) {
    Node* tmp;
    while (node) {
        tmp = node;
        node = node->next;
        free(tmp);
    }
}

// Create a new TreeNode
TreeNode* createTreeNode(const char* data) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (newNode) {
        strncpy(newNode->data, data, sizeof(newNode->data));
        newNode->left = newNode->right = NULL;
    }
    return newNode;
}

// Insert a new node in the binary tree
TreeNode* insertInTree(TreeNode* node, const char* data) {
    if (node == NULL) {
        return createTreeNode(data);
    }
    if (strcmp(data, node->data) < 0) {
        node->left = insertInTree(node->left, data);
    } else {
        node->right = insertInTree(node->right, data);
    }
    return node;
}

// Pre-order traversal of the binary tree
void preOrder(TreeNode* root) {
    if (root != NULL) {
        printf("%s ", root->data);
        preOrder(root->left);
        preOrder(root->right);
    }
}

// Free the binary tree memory
void freeTree(TreeNode* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}