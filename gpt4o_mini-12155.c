//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 20

// Define a structure for a Node in the linked list
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Define a structure for a binary tree node
typedef struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

// Function to create a new linked list node
Node* createLinkedListNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to create a new tree node
TreeNode* createTreeNode(int data) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function for inserting data into the binary tree
TreeNode* insertTreeNode(TreeNode* root, int data) {
    if (root == NULL) {
        return createTreeNode(data);
    }
    if (data < root->data) {
        root->left = insertTreeNode(root->left, data);
    } else {
        root->right = insertTreeNode(root->right, data);
    }
    return root;
}

// Function to print the linked list
void printLinkedList(Node* head) {
    Node* current = head;
    printf("Linked List: ");
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

// Function to print the binary tree in-order
void printTreeInOrder(TreeNode* root) {
    if (root != NULL) {
        printTreeInOrder(root->left);
        printf("%d ", root->data);
        printTreeInOrder(root->right);
    }
}

// Function to generate a random number between min and max
int getRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Create a linked list with some random data
    Node* head = createLinkedListNode(getRandomNumber(1, 100));
    Node* current = head;
    for (int i = 1; i < MAX_NODES; i++) {
        current->next = createLinkedListNode(getRandomNumber(1, 100));
        current = current->next;
    }

    // Print the linked list
    printLinkedList(head);

    // Create a binary tree and insert random data
    TreeNode* root = NULL;
    for (int i = 0; i < MAX_NODES; i++) {
        root = insertTreeNode(root, getRandomNumber(1, 100));
    }

    // Print the binary tree in-order
    printf("Binary Tree In-Order: ");
    printTreeInOrder(root);
    printf("\n");

    // Free linked list memory
    current = head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }

    // Free binary tree memory using a post-order traversal
    void freeTree(TreeNode* root) {
        if (root != NULL) {
            freeTree(root->left);
            freeTree(root->right);
            free(root);
        }
    }
    
    freeTree(root);

    return 0;
}