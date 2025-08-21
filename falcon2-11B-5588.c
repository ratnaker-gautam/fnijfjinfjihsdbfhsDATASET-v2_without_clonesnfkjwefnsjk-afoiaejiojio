//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to represent a node in the binary search tree
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Define a function to insert a new node into the binary search tree
void insert(struct Node** root, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = newNode->right = NULL;

    if (*root == NULL) {
        *root = newNode;
    } else {
        struct Node* current = *root;
        while (1) {
            if (data < current->data) {
                if (current->left == NULL) {
                    current->left = newNode;
                    break;
                } else {
                    current = current->left;
                }
            } else {
                if (current->right == NULL) {
                    current->right = newNode;
                    break;
                } else {
                    current = current->right;
                }
            }
        }
    }
}

// Define a function to search for a node in the binary search tree
int search(struct Node* root, int data) {
    if (root == NULL) {
        return 0;
    } else if (root->data == data) {
        return 1;
    } else if (data < root->data) {
        return search(root->left, data);
    } else {
        return search(root->right, data);
    }
}

// Define a function to print the binary search tree in pre-order traversal
void preorder(struct Node* root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

int main() {
    // Create the root node of the binary search tree
    struct Node* root = NULL;

    // Insert some nodes into the binary search tree
    insert(&root, 50);
    insert(&root, 30);
    insert(&root, 20);
    insert(&root, 40);
    insert(&root, 70);
    insert(&root, 60);
    insert(&root, 80);
    insert(&root, 90);

    // Search for a node in the binary search tree
    int data = 60;
    if (search(root, data)) {
        printf("Node with data %d found!\n", data);
    } else {
        printf("Node with data %d not found.\n", data);
    }

    // Print the binary search tree in pre-order traversal
    printf("Pre-order traversal of the binary search tree:\n");
    preorder(root);

    return 0;
}