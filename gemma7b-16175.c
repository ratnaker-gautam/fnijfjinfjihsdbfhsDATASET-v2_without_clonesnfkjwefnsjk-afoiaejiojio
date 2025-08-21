//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

// Define a binary tree node structure
struct node {
    int data;
    struct node* left;
    struct node* right;
};

// Traverse a binary tree recursively
void traverse(struct node* node)
{
    if (node)
    {
        traverse(node->left);
        printf("%d ", node->data);
        traverse(node->right);
    }
}

// Search for a node in a binary tree recursively
struct node* search(struct node* node, int data)
{
    if (node)
    {
        if (node->data == data)
        {
            return node;
        }
        else if (node->data < data)
        {
            return search(node->right, data);
        }
        else
        {
            return search(node->left, data);
        }
    }

    return NULL;
}

int main()
{
    struct node* root = NULL;

    // Create a binary tree
    root = search(root, 10);
    root = search(root, 20);
    root = search(root, 30);
    root = search(root, 40);
    root = search(root, 50);

    // Traverse the binary tree
    traverse(root);

    // Search for a node in the binary tree
    struct node* foundNode = search(root, 30);

    // Print the found node data
    if (foundNode)
    {
        printf("Found node data: %d", foundNode->data);
    }
    else
    {
        printf("Node not found");
    }

    return 0;
}