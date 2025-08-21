//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

// Node definition for Linked List
typedef struct LLNode {
    int data;
    struct LLNode* next;
} LLNode;

// Node definition for Binary Tree
typedef struct TreeNode {
    int data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Function prototypes
void displayArray(int arr[], int size);
void displayLinkedList(LLNode* head);
void displayBinaryTree(TreeNode* root, int space);
LLNode* createLinkedList(int arr[], int size);
TreeNode* createBinaryTree(int arr[], int size);
TreeNode* insertBinaryTree(TreeNode* node, int data);

// Main function
int main() {
    // Example array
    int arr[] = {10, 20, 30, 40, 50};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Array Visualization:\n");
    displayArray(arr, size);

    // Create and display Linked List
    LLNode* head = createLinkedList(arr, size);
    printf("\nLinked List Visualization:\n");
    displayLinkedList(head);

    // Create and display Binary Tree
    TreeNode* root = NULL;
    for (int i = 0; i < size; i++) {
        root = insertBinaryTree(root, arr[i]);
    }
    printf("\nBinary Tree Visualization:\n");
    displayBinaryTree(root, 0);

    // Free allocated memory (linked list and binary tree)
    // Implement freeing memory in real scenarios
    return 0;
}

// Function to display array
void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to create a linked list from an array
LLNode* createLinkedList(int arr[], int size) {
    LLNode* head = NULL;
    LLNode* tail = NULL;

    for (int i = 0; i < size; i++) {
        LLNode* newNode = (LLNode*)malloc(sizeof(LLNode));
        newNode->data = arr[i];
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    return head;
}

// Function to display linked list
void displayLinkedList(LLNode* head) {
    LLNode* current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

// Function to insert into binary tree
TreeNode* insertBinaryTree(TreeNode* node, int data) {
    if (node == NULL) {
        TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
        newNode->data = data;
        newNode->left = newNode->right = NULL;
        return newNode;
    }

    if (data < node->data)
        node->left = insertBinaryTree(node->left, data);
    else
        node->right = insertBinaryTree(node->right, data);

    return node;
}

// Function to display binary tree
void displayBinaryTree(TreeNode* root, int space) {
    if (root == NULL)
        return;

    space += 10; // Increase distance between levels
    displayBinaryTree(root->right, space); // Process right child first

    printf("\n");
    for (int i = 10; i < space; i++)
        printf(" "); // Print spaces for proper formatting
    printf("%d\n", root->data); // Print node value

    displayBinaryTree(root->left, space); // Process left child
}