//Code Llama-13B DATASET v1.0 Category: Binary search trees ; Style: random
/*
 * C Binary search trees example program
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for a node in the binary search tree
struct Node {
    int key;
    char value[50];
    struct Node *left;
    struct Node *right;
};

// Function to create a new node
struct Node* createNode(int key, char* value) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->key = key;
    strcpy(node->value, value);
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a new node into the binary search tree
void insertNode(struct Node** root, struct Node* node) {
    if (*root == NULL) {
        *root = node;
    } else {
        struct Node* current = *root;
        while (current != NULL) {
            if (current->key > node->key) {
                if (current->left == NULL) {
                    current->left = node;
                    break;
                } else {
                    current = current->left;
                }
            } else if (current->key < node->key) {
                if (current->right == NULL) {
                    current->right = node;
                    break;
                } else {
                    current = current->right;
                }
            } else {
                break;
            }
        }
    }
}

// Function to find a node in the binary search tree
struct Node* findNode(struct Node* root, int key) {
    struct Node* current = root;
    while (current != NULL) {
        if (current->key == key) {
            return current;
        } else if (current->key > key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return NULL;
}

// Function to delete a node from the binary search tree
void deleteNode(struct Node** root, int key) {
    struct Node* current = *root;
    struct Node* parent = NULL;
    while (current != NULL && current->key != key) {
        parent = current;
        if (current->key > key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    if (current == NULL) {
        return;
    }
    if (current->left == NULL && current->right == NULL) {
        if (parent == NULL) {
            *root = NULL;
        } else if (parent->left == current) {
            parent->left = NULL;
        } else {
            parent->right = NULL;
        }
        free(current);
    } else if (current->left != NULL && current->right != NULL) {
        struct Node* temp = current->right;
        while (temp->left != NULL) {
            temp = temp->left;
        }
        current->key = temp->key;
        strcpy(current->value, temp->value);
        deleteNode(&current->right, temp->key);
    } else if (current->left != NULL) {
        if (parent == NULL) {
            *root = current->left;
        } else if (parent->left == current) {
            parent->left = current->left;
        } else {
            parent->right = current->left;
        }
        free(current);
    } else {
        if (parent == NULL) {
            *root = current->right;
        } else if (parent->left == current) {
            parent->left = current->right;
        } else {
            parent->right = current->right;
        }
        free(current);
    }
}

// Function to print the binary search tree
void printTree(struct Node* root) {
    if (root == NULL) {
        return;
    }
    printTree(root->left);
    printf("%d: %s\n", root->key, root->value);
    printTree(root->right);
}

int main() {
    struct Node* root = NULL;
    insertNode(&root, createNode(10, "apple"));
    insertNode(&root, createNode(20, "banana"));
    insertNode(&root, createNode(30, "cherry"));
    insertNode(&root, createNode(40, "date"));
    insertNode(&root, createNode(50, "elderberry"));
    insertNode(&root, createNode(60, "fig"));
    insertNode(&root, createNode(70, "grape"));
    insertNode(&root, createNode(80, "honeydew"));
    insertNode(&root, createNode(90, "jackfruit"));
    insertNode(&root, createNode(100, "kiwi"));
    printTree(root);
    deleteNode(&root, 50);
    deleteNode(&root, 10);
    printTree(root);
    return 0;
}