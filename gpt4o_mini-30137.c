//GPT-4o-mini DATASET v1.0 Category: Binary search trees ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

// Structure for a binary search tree node
typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

// Function to create a new node with given data
Node* createNode(int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) {
        fprintf(stderr, "Memory allocation failed for node %d\n", data);
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to insert a new node in the Binary Search Tree
Node* insert(Node* root, int data) {
    if (root == NULL) {
        return createNode(data);
    }
    if (data < root->data) {
        root->left = insert(root->left, data);
    } else if (data > root->data) {
        root->right = insert(root->right, data);
    }
    // Return the unchanged root pointer
    return root;
}

// Function to search for a node with given data
Node* search(Node* root, int data) {
    if (root == NULL || root->data == data) {
        return root;
    }
    if (data < root->data) {
        return search(root->left, data);
    }
    return search(root->right, data);
}

// Function to find the minimum value node in a tree
Node* findMin(Node* root) {
    Node* current = root;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

// Function to delete a node with given data
Node* deleteNode(Node* root, int data) {
    if (root == NULL) {
        return root;
    }
    if (data < root->data) {
        root->left = deleteNode(root->left, data);
    } else if (data > root->data) {
        root->right = deleteNode(root->right, data);
    } else {
        // Node with only one child or no child
        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }
        // Node with two children: Get the inorder successor
        Node *temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

// Function to perform in-order traversal of the BST
void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

// Function to perform pre-order traversal of the BST
void preorder(Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Function to perform post-order traversal of the BST
void postorder(Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

// Main function to demonstrate the workings of the Binary Search Tree
int main() {
    Node *root = NULL;

    // Insert some random values into the BST
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    // Print the in-order traversal of the tree
    printf("In-order traversal of the BST:\n");
    inorder(root);
    printf("\n");

    // Searching for a value
    int searchVal = 40;
    Node *foundNode = search(root, searchVal);
    if(foundNode) {
        printf("Value %d found in the BST.\n", searchVal);
    } else {
        printf("Value %d not found in the BST.\n", searchVal);
    }

    // Deleting a node
    printf("Deleting value: 20\n");
    root = deleteNode(root, 20);
    
    printf("In-order traversal after deletion:\n");
    inorder(root);
    printf("\n");

    // Clean up the memory (delete all nodes)
    root = deleteNode(root, 30);
    root = deleteNode(root, 40);
    root = deleteNode(root, 60);
    root = deleteNode(root, 70);
    root = deleteNode(root, 80);
    root = deleteNode(root, 50); // Final deletion

    printf("BST cleaned and memory freed. Goodbye!\n");
    return 0;
}