//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 100

// Node structure definition
typedef struct node
{
    int data;
    struct node* left;
    struct node* right;
} node;

// Function to create a new node with the given data
node* createNode(int data)
{
    node* newNode = (node*)malloc(sizeof(node));
    if (!newNode)
    {
        printf("Memory error\n");
        return NULL;
    }

    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Function to insert a node with the given data into the tree
node* insertNode(node* root, int data)
{
    if (root == NULL)
        return createNode(data);

    if (data < root->data)
        root->left = insertNode(root->left, data);
    else if (data > root->data)
        root->right = insertNode(root->right, data);

    return root;
}

// Function to search for a node with the given data in the tree
node* searchNode(node* root, int data)
{
    if (root == NULL || root->data == data)
        return root;

    if (data < root->data)
        return searchNode(root->left, data);
    else
        return searchNode(root->right, data);
}

// Function to delete a node with the given data from the tree
node* deleteNode(node* root, int data)
{
    if (root == NULL)
        return root;

    if (data < root->data)
        root->left = deleteNode(root->left, data);
    else if (data > root->data)
        root->right = deleteNode(root->right, data);
    else
    {
        if (root->left == NULL)
        {
            free(root);
            return root->right;
        }
        else if (root->right == NULL)
        {
            free(root);
            return root->left;
        }

        node* temp = searchNode(root->right, data);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// Function to print the tree inorder
void printInorder(node* root)
{
    if (root == NULL)
        return;

    printInorder(root->left);
    printf("%d ", root->data);
    printInorder(root->right);
}

int main()
{
    node* root = NULL;

    // Insert nodes
    root = insertNode(root, 50);
    root = insertNode(root, 30);
    root = insertNode(root, 20);
    root = insertNode(root, 40);
    root = insertNode(root, 70);
    root = insertNode(root, 60);
    root = insertNode(root, 80);

    // Print the tree inorder
    printf("Inorder traversal of the given tree\n");
    printInorder(root);

    // Search for a node with data 60
    node* searchResult = searchNode(root, 60);
    if (searchResult!= NULL)
        printf("Node found with data %d\n", searchResult->data);
    else
        printf("Node not found\n");

    // Delete a node with data 20
    root = deleteNode(root, 20);

    // Print the tree inorder after deletion
    printf("\nInorder traversal of the tree after deleting node with data 20\n");
    printInorder(root);

    return 0;
}