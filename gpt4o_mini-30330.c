//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

typedef struct TreeNode {
    int data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* createNode(int data) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void* traverseTree(void* arg) {
    TreeNode* node = (TreeNode*)arg;
    
    if (node == NULL) {
        return NULL;
    }

    printf("%d ", node->data);
    fflush(stdout);
    usleep(500000); // Sleep for 0.5 seconds to visualize traversal

    pthread_t leftThread, rightThread;

    // Create a thread for left child
    if (node->left != NULL) {
        pthread_create(&leftThread, NULL, traverseTree, node->left);
    } 

    // Create a thread for right child
    if (node->right != NULL) {
        pthread_create(&rightThread, NULL, traverseTree, node->right);
    }

    // Wait for left thread to finish if it was created
    if (node->left != NULL) {
        pthread_join(leftThread, NULL);
    }

    // Wait for right thread to finish if it was created
    if (node->right != NULL) {
        pthread_join(rightThread, NULL);
    }

    return NULL;
}

int main() {
    // Create a sample binary tree
    TreeNode* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->left = createNode(6);
    root->right->right = createNode(7);

    printf("Starting tree traversal:\n");
    pthread_t rootThread;

    // Start traversing from the root node
    pthread_create(&rootThread, NULL, traverseTree, root);
    
    // Wait for the root thread to finish
    pthread_join(rootThread, NULL);
    
    printf("\nTraversal complete!\n");

    // Free allocated memory (not shown for brevity)
    // In a real application, you should also implement a proper cleanup function to free nodes.

    return 0;
}