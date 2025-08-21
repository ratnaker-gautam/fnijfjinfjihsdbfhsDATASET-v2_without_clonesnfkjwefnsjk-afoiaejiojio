//GPT-4o-mini DATASET v1.0 Category: Binary search trees ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for each node in the binary search tree
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Memory error\n");
        return NULL;
    }
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to insert a new node into the BST
struct Node* insert(struct Node* root, int data) {
    // If the tree is empty, return a new node
    if (root == NULL) {
        return createNode(data);
    }

    // Otherwise, recur down the tree
    if (data < root->data) {
        root->left = insert(root->left, data);
    } else {
        root->right = insert(root->right, data);
    }

    // Return the unchanged node pointer
    return root;
}

// Function to search for a value in the BST
struct Node* search(struct Node* root, int data) {
    // Base Cases: root is null or data is present at root
    if (root == NULL || root->data == data) {
        return root;
    }

    // Value is greater than root's data
    if (data > root->data) {
        return search(root->right, data);
    }

    // Value is less than root's data
    return search(root->left, data);
}

// Function to find the minimum value node in the BST
struct Node* findMin(struct Node* root) {
    struct Node* current = root;
    // Loop down to find the leftmost leaf
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

// Function to delete a node from the BST
struct Node* deleteNode(struct Node* root, int data) {
    // Base case
    if (root == NULL) {
        return root;
    }

    // Recursive case: traverse the tree
    if (data < root->data) {
        root->left = deleteNode(root->left, data);
    } else if (data > root->data) {
        root->right = deleteNode(root->right, data);
    } else {
        // Node with only one child or no child
        if (root->left == NULL) {
            struct Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Node* temp = root->left;
            free(root);
            return temp;
        }

        // Node with two children: get the inorder successor (smallest in the right subtree)
        struct Node* temp = findMin(root->right);

        // Copy the inorder successor's content to this node
        root->data = temp->data;

        // Delete the inorder successor
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// Function to perform inorder traversal of the BST
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

// Function to perform preorder traversal of the BST
void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Function to perform postorder traversal of the BST
void postorder(struct Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

int main() {
    struct Node* root = NULL;

    // Creating the BST by inserting nodes
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 70);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Inorder traversal of the given tree:\n");
    inorder(root);

    printf("\nPreorder traversal of the given tree:\n");
    preorder(root);

    printf("\nPostorder traversal of the given tree:\n");
    postorder(root);

    // Searching for nodes in the BST
    int searchKey = 40;
    struct Node* searchResult = search(root, searchKey);
    if (searchResult != NULL) {
        printf("\nNode %d found in the tree.\n", searchKey);
    } else {
        printf("\nNode %d not found in the tree.\n", searchKey);
    }

    // Deleting a node
    printf("\nDeleting node 20...\n");
    root = deleteNode(root, 20);
    printf("Inorder traversal after deletion:\n");
    inorder(root);

    printf("\nDeleting node 30...\n");
    root = deleteNode(root, 30);
    printf("Inorder traversal after deletion:\n");
    inorder(root);

    printf("\nDeleting node 50...\n");
    root = deleteNode(root, 50);
    printf("Inorder traversal after deletion:\n");
    inorder(root);

    return 0;
}